#pragma once
#include "Graph.hpp"

class Scheduler {
public:
    explicit Scheduler(NetlistGraph& graph) : graph_(graph) {}
    int compute_levels();
    void parallel_schedule_validation(size_t num_threads);

private:
    NetlistGraph& graph_;
    int max_depth_{-1};
};
