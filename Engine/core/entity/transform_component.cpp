#include "transform_component.h"

namespace ds::ecs {
void
register_transform_components(flecs::world& world) {
    world.component<LocalTransform>("ds::ecs::LocalTransform");
    world.component<WorldTransform>("ds::ecs::WorldTransform");
}

void
register_transform_systems(flecs::world& world) {
    world.system<const ds::ecs::LocalTransform, ds::ecs::WorldTransform>("UpdateTransformMatrices")
        .kind(flecs::OnUpdate)
        .multi_threaded()
        .each([](const ds::ecs::LocalTransform& local, ds::ecs::WorldTransform& out_world) {
            if (local.dirty_flags == ds::ecs::DIRTY_NONE && out_world.has_valid_matrices) {
                return;
            }

            using namespace DirectX;

            XMVECTOR pos = XMLoadFloat3(&local.position);
            XMVECTOR rot = XMLoadFloat4(&local.rotation);
            XMVECTOR scl = XMLoadFloat3(&local.scale);

            // SRT (Scale -> Rotate -> Translate) matching your previous order
            XMMATRIX m_scale = XMMatrixScalingFromVector(scl);
            XMMATRIX m_rot   = XMMatrixRotationQuaternion(rot);
            XMMATRIX m_trans = XMMatrixTranslationFromVector(pos);

            XMMATRIX m_world = m_scale * m_rot * m_trans;
            XMStoreFloat4x4(&out_world.to_world, m_world);

            // Inverse of rotation * scale (without translation), matching your previous inv_world
            XMMATRIX m_rs = m_scale * m_rot;
            XMVECTOR det;
            XMMATRIX m_inv_rs = XMMatrixInverse(&det, m_rs);
            XMStoreFloat4x4(&out_world.inv_world, m_inv_rs);

            out_world.forward            = ds::ecs::compute_forward(local.rotation);
            out_world.has_valid_matrices = true;
        });

    // Clear dirty flags after systems that need them have run in the frame
    world.system<ds::ecs::LocalTransform>("ClearTransformDirtyFlags")
        .kind(flecs::PostUpdate)
        .multi_threaded()
        .each([](ds::ecs::LocalTransform& local) { local.dirty_flags = ds::ecs::DIRTY_NONE; });
}

flecs::entity
create_transform_entity(flecs::world& world,
                        const char   *name,     /* = nullptr,*/
                        math::v3      position, /* = { 0.0f, 0.0f, 0.0f },*/
                        math::v4      rotation, /* = { 0.0f, 0.0f, 0.0f, 1.0f },*/
                        math::v3      scale     /* = { 1.0f, 1.0f, 1.0f }) */
) {
    flecs::entity e = name ? world.entity(name) : world.entity();
    ASSERT(e.is_valid());

    e.set<LocalTransform>({ position, rotation, scale, DIRTY_ALL });
    e.set<WorldTransform>({});

    ASSERT(e.has<LocalTransform>() && e.has<WorldTransform>());
    return e;
}

void
destroy_entity_by_id(flecs::world& world, flecs::entity_t id) {
    if (id == 0) {
        return;
    }

    flecs::entity e = world.entity(id);
    // Read id/name while still alive, before destruct()
    const flecs::entity_t entity_id = e.id();
    const std::string     entity_name(e.name().c_str());
    
    if (!e.is_alive()) {
        ds::Log::Info("[Entity {} ID:{}] was already dead.", entity_name, entity_id);
        return;
    }

    e.destruct();
    ds::Log::Info("[Entity {} ID:{}] destroyed.", entity_name, entity_id);
}

} // namespace ds::ecs