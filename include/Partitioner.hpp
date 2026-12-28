#pragma once
#include "Graph.hpp"

class Partitioner {
public:
    explicit Partitioner(NetlistGraph& graph) : graph_(graph) {}
    void run_bipartition();
    size_t calculate_cut_size() const;

private:
    NetlistGraph& graph_;
    int calculate_node_gain(uint32_t node_id) const;
};
