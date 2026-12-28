#include "Graph.hpp"
#include <stdexcept>

uint32_t NetlistGraph::add_node(const std::string& name, GateType type) {
    if (name_to_id_.find(name) != name_to_id_.end()) {
        throw std::invalid_argument("Node already exists: " + name);
    }
    uint32_t id = static_cast<uint32_t>(nodes_.size());
    auto node = std::make_unique<Node>();
    node->id = id;
    node->name = name;
    node->type = type;

    nodes_.push_back(std::move(node));
    name_to_id_[name] = id;
    return id;
}

void NetlistGraph::add_wire(uint32_t driver_id, uint32_t load_id) {
    if (driver_id >= nodes_.size() || load_id >= nodes_.size()) {
        throw std::out_of_range("Invalid Node ID in add_wire");
    }
    nodes_[driver_id]->fanout.push_back(load_id);
    nodes_[load_id]->fanin.push_back(driver_id);
}

Node* NetlistGraph::get_node(uint32_t id) {
    return (id < nodes_.size()) ? nodes_[id].get() : nullptr;
}

const Node* NetlistGraph::get_node(uint32_t id) const {
    return (id < nodes_.size()) ? nodes_[id].get() : nullptr;
}
