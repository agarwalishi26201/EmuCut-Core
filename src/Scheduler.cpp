#include "Scheduler.hpp"
#include <queue>
#include <thread>
#include <iostream>
#include <algorithm>

int Scheduler::compute_levels() {
    size_t total = graph_.size();
    std::vector<int> in_degree(total, 0);
    std::queue<uint32_t> ready_queue;

    for (size_t i = 0; i < total; ++i) {
        in_degree[i] = graph_.get_node(i)->fanin.size();
        if (in_degree[i] == 0) {
            ready_queue.push(i);
            graph_.get_node(i)->level = 0;
        }
    }

    int max_level = 0;
    while (!ready_queue.empty()) {
        uint32_t curr_id = ready_queue.front();
        ready_queue.pop();

        Node* curr_node = graph_.get_node(curr_id);
        max_level = std::max(max_level, curr_node->level);

        for (uint32_t fanout_id : curr_node->fanout) {
            Node* next_node = graph_.get_node(fanout_id);
            next_node->level = std::max(next_node->level, curr_node->level + 1);

            if (--in_degree[fanout_id] == 0) {
                ready_queue.push(fanout_id);
            }
        }
    }
    max_depth_ = max_level;
    return max_depth_;
}

void Scheduler::parallel_schedule_validation(size_t num_threads) {
    if (max_depth_ < 0) compute_levels();

    std::vector<std::vector<uint32_t>> level_buckets(max_depth_ + 1);
    for (const auto& node : graph_.nodes()) {
        if (node->level >= 0) {
            level_buckets[node->level].push_back(node->id);
        }
    }

    for (int lvl = 0; lvl <= max_depth_; ++lvl) {
        const auto& gates = level_buckets[lvl];
        if (gates.empty()) continue;

        size_t chunk = (gates.size() + num_threads - 1) / num_threads;
        std::vector<std::thread> workers;

        for (size_t t = 0; t < num_threads; ++t) {
            size_t start = t * chunk;
            size_t end = std::min(start + chunk, gates.size());
            if (start >= end) break;

            workers.emplace_back([this, &gates, start, end]() {
                for (size_t idx = start; idx < end; ++idx) {
                    const Node* n = graph_.get_node(gates[idx]);
                    for (uint32_t input_id : n->fanin) {
                        if (graph_.get_node(input_id)->level >= n->level) {
                            std::cerr << "Dependency violation: " << n->name << "\n";
                        }
                    }
                }
            });
        }
        for (auto& w : workers) {
            if (w.joinable()) w.join();
        }
    }
}
