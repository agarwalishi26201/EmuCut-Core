#include "Partitioner.hpp"

void Partitioner::run_bipartition() {
    size_t total = graph_.size();
    if (total == 0) return;

    for (size_t i = 0; i < total; ++i) {
        graph_.get_node(i)->partition = (i < total / 2) ? 0 : 1;
    }

    bool improved = true;
    int max_passes = 10;
    while (improved && max_passes-- > 0) {
        improved = false;
        for (size_t i = 0; i < total; ++i) {
            Node* node = graph_.get_node(i);
            int gain = calculate_node_gain(node->id);
            if (gain > 0) {
                node->partition = 1 - node->partition;
                improved = true;
            }
        }
    }
}

int Partitioner::calculate_node_gain(uint32_t node_id) const {
    const Node* node = graph_.get_node(node_id);
    int current_part = node->partition;
    int external_edges = 0;
    int internal_edges = 0;

    auto check_edge = [&](uint32_t neighbor_id) {
        if (graph_.get_node(neighbor_id)->partition != current_part) {
            external_edges++;
        } else {
            internal_edges++;
        }
    };

    for (uint32_t in : node->fanin) check_edge(in);
    for (uint32_t out : node->fanout) check_edge(out);

    return external_edges - internal_edges;
}

size_t Partitioner::calculate_cut_size() const {
    size_t cut = 0;
    for (const auto& node : graph_.nodes()) {
        for (uint32_t out_id : node->fanout) {
            if (node->partition != graph_.get_node(out_id)->partition) {
                cut++;
            }
        }
    }
    return cut;
}
