#pragma once

#include "common.h"
#include "flecs.h"
#include "utilities/math_types.h"

namespace ds::ecs {

enum TransformDirtyFlags : u8 {
    DIRTY_NONE     = 0,
    DIRTY_POSITION = 1 << 0,
    DIRTY_ROTATION = 1 << 1,
    DIRTY_SCALE    = 1 << 2,
    DIRTY_ALL      = DIRTY_POSITION | DIRTY_ROTATION | DIRTY_SCALE
};

struct DS_API LocalTransform {
    math::v3 position{ 0.0f, 0.0f, 0.0f };
    math::v4 rotation{ 0.0f, 0.0f, 0.0f, 1.0f }; // Quaternion stored as XMFLOAT4 (x, y, z, w)
    math::v3 scale{ 1.0f, 1.0f, 1.0f };
    u8       dirty_flags{ DIRTY_ALL };
};

struct DS_API WorldTransform {
    math::m4x4 to_world;
    math::m4x4 inv_world;
    math::v3   forward{ 0.0f, 0.0f, -1.0f };
    bool       has_valid_matrices{ false };
};

inline void
set_position(LocalTransform& t, const ds::math::v3& pos) {
    t.position = pos;
    t.dirty_flags |= DIRTY_POSITION;
}

inline void
set_rotation_quat(LocalTransform& t, const ds::math::v4& quat) {
    t.rotation = quat;
    t.dirty_flags |= DIRTY_ROTATION;
}

inline void
set_scale(LocalTransform& t, const ds::math::v3& scale) {
    t.scale = scale;
    t.dirty_flags |= DIRTY_SCALE;
}

inline ds::math::v3
compute_forward(const ds::math::v4& quat_xyzw) {
#if defined(_WIN64)
    const DirectX::XMVECTOR q       = DirectX::XMLoadFloat4(&quat_xyzw);
    const DirectX::XMVECTOR front   = DirectX::XMVectorSet(0.0f, 0.0f, -1.0f, 0.0f);
    const DirectX::XMVECTOR rotated = DirectX::XMVector3Rotate(front, q);

    ds::math::v3            out;
    DirectX::XMStoreFloat3(&out, rotated);
    return out;
#else
    (void)quat_xyzw;
    return ds::math::v3{ 0.0f, 0.0f, -1.0f };
#endif
}

void DS_API register_transform_components(flecs::world& world);
void DS_API register_transform_systems(flecs::world& world);

flecs::entity DS_API create_transform_entity(flecs::world& world,
                                      const char   *name     = nullptr,
                                      math::v3      position = { 0.0f, 0.0f, 0.0f },
                                      math::v4      rotation = { 0.0f, 0.0f, 0.0f, 1.0f },
                                      math::v3      scale    = { 1.0f, 1.0f, 1.0f });

void DS_API destroy_entity_by_id(flecs::world& world, flecs::entity_t id);

} // namespace ds::ecs