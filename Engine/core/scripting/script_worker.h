#pragma once

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <thread>
#include <vector>
#include <flecs.h>
#include "script_component.h"

namespace ds::scripting {

struct WorkerScriptJob {
    flecs::entity_t entity_id{ 0 };
    uint32_t        script_id{ 0 };
    float           dt{ 0.0f };
    ds::math::v3    current_pos{ 0.0f, 0.0f, 0.0f };
};

class DS_API DedicatedScriptRunner {
  public:
    DedicatedScriptRunner(flecs::world& world, ScriptCommandQueue& queue);

    ~DedicatedScriptRunner();

    // Call on main thread each frame to snapshot worker script entities & dispatch
    void dispatch_frame(f32 dt);

    // Call on main thread before systems that consume script outputs
    void wait_and_apply(f32 /*dt*/);

  private:
    void run_loop();

  private:
    flecs::world&                world_;
    ScriptCommandQueue&          queue_;
    std::thread                  thread_;
    std::mutex                   mtx_;
    std::condition_variable      cv_;
    std::vector<WorkerScriptJob> pending_jobs_;
    std::atomic<bool>            stop_;
    std::atomic<bool>            done_{ true };
    bool                         has_work_;
};

} // namespace ds::scripting