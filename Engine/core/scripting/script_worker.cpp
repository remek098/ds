#include "script_worker.h"

namespace ds::scripting {
DedicatedScriptRunner::DedicatedScriptRunner(flecs::world& world, ScriptCommandQueue& queue)
    : world_(world), queue_(queue), stop_(false), has_work_(false) {
    thread_ = std::thread([this]() { run_loop(); });
}

DedicatedScriptRunner::~DedicatedScriptRunner() {
    {
        std::lock_guard<std::mutex> lock(mtx_);
        stop_     = true;
        has_work_ = true;
    }
    cv_.notify_one();
    if (thread_.joinable()) {
        thread_.join();
    }
}

void
DedicatedScriptRunner::dispatch_frame(f32 dt) {
    std::vector<WorkerScriptJob> jobs;

    // Query entities with ScriptComponent + ScriptWorkerThread on main thread
    auto q =
        world_.query_builder<const ScriptComponent, const ds::ecs::LocalTransform>().with<ScriptWorkerThread>().build();

    q.each([&](flecs::entity e, const ScriptComponent& sc, const ds::ecs::LocalTransform& local) {
        jobs.push_back(WorkerScriptJob{ e.id(), sc.script_id, dt, local.position });
    });

    {
        std::lock_guard<std::mutex> lock(mtx_);
        pending_jobs_ = std::move(jobs);
        done_         = false;
        has_work_     = true;
    }
    cv_.notify_one();
}

void
DedicatedScriptRunner::wait_and_apply(f32 /*dt*/) {
    {
        std::unique_lock<std::mutex> lock(mtx_);
        cv_.wait(lock, [this]() { return done_.load() || stop_.load(); });
    }
    queue_.flush(world_);
}

void
DedicatedScriptRunner::run_loop() {
    while (true) {
        std::vector<WorkerScriptJob> jobs;
        {
            std::unique_lock<std::mutex> lock(mtx_);
            cv_.wait(lock, [this]() { return has_work_ || stop_.load(); });
            if (stop_.load() && !has_work_) {
                return;
            }
            jobs      = std::move(pending_jobs_);
            has_work_ = false;
        }

        // Execute off-thread script logic; write intents to queue_, not directly to ECS tables
        for (const auto& job : jobs) {
            if (job.script_id == 202) {
                ds::math::v3 next_pos{ job.current_pos.x + 1.0f * job.dt, job.current_pos.y, job.current_pos.z };
                queue_.push(ScriptCommand{ ScriptCommand::Type::SetPosition, job.entity_id, next_pos });
            }
        }

        {
            std::lock_guard<std::mutex> lock(mtx_);
            done_ = true;
        }
        cv_.notify_one();
    }
}
} // namespace ds::scripting