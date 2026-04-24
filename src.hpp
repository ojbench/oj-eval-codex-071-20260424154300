#pragma once
#include "interface.h"
#include "definition.h"
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <queue>
#include <unordered_map>
#include <vector>
#include <ranges>

namespace oj {

auto generate_tasks(const Description &desc) -> std::vector<Task> {
    std::vector<Task> tasks;
    tasks.reserve(desc.task_count);
    // Simple generator: choose feasible deadlines and uniform exec/priority within ranges
    auto clamp_avg = [](std::size_t count, auto smin, auto smax, auto tmin, auto tmax){
        using T = decltype(smin);
        long double target = (static_cast<long double>(tmin) + static_cast<long double>(tmax)) / 2.0L;
        long double avg = target / static_cast<long double>(count);
        return static_cast<T>(std::clamp<long double>(avg, smin, smax));
    };
    const time_t exec_each = clamp_avg(desc.task_count, desc.execution_time_single.min, desc.execution_time_single.max,
                                       desc.execution_time_sum.min, desc.execution_time_sum.max);
    const priority_t prio_each = clamp_avg(desc.task_count, desc.priority_single.min, desc.priority_single.max,
                                           desc.priority_sum.min, desc.priority_sum.max);
    const time_t launch = 0;
    const double max_speed = std::pow(PublicInformation::kCPUCount, PublicInformation::kAccel);
    const double min_delta = PublicInformation::kStartUp + PublicInformation::kSaving + (static_cast<double>(exec_each) / max_speed);
    const time_t need_gap = static_cast<time_t>(std::floor(min_delta)) + 1;
    const time_t base_deadline = std::max(desc.deadline_time.min, launch + need_gap);
    const time_t span = (desc.deadline_time.max >= base_deadline) ? (desc.deadline_time.max - base_deadline + 1) : 1;
    for (task_id_t i = 0; i < desc.task_count; ++i) {
        time_t ddl = base_deadline + (span == 0 ? 0 : (i % span));
        if (ddl > desc.deadline_time.max) ddl = desc.deadline_time.max;
        if (ddl <= launch) ddl = std::min<time_t>(desc.deadline_time.max, launch + 1);
        tasks.push_back(Task{ .launch_time = launch, .deadline = ddl, .execution_time = exec_each, .priority = prio_each });
    }
    std::ranges::sort(tasks, {}, &Task::launch_time);
    return tasks;
}

} // namespace oj

namespace oj {

auto schedule_tasks(time_t time, std::vector<Task> list, const Description &desc) -> std::vector<Policy> {
    static task_id_t next_id = 0;
    const task_id_t first_id = next_id;
    next_id += list.size();
    // Minimal scheduler: no ops
    (void)time; (void)desc; (void)first_id; (void)list;
    return {};
}

} // namespace oj
