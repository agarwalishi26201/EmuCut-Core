#pragma once
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <cstdint>

enum class GateType {
    INPUT,
    OUTPUT,
    AND,
    OR,
    XOR,
    NOT,
    FLOP
};

struct Node {
    uint32_t id;
    std::string name;
    GateType type;
    std::vector<uint32_t> fanin;   
    std::vector<uint32_t> fanout;  
    int level{-1};                 
    int partition{-1};             
};

class NetlistGraph {
public:
    uint32_t add_node(const std::string& name, GateType type);
    void add_wire(uint32_t driver_id, uint32_t load_id);
    
    Node* get_node(uint32_t id);
    const Node* get_node(uint32_t id) const;
    
    size_t size() const { return nodes_.size(); }
    const std::vector<std::unique_ptr<Node>>& nodes() const { return nodes_; }

private:
    std::vector<std::unique_ptr<Node>> nodes_;
    std::unordered_map<std::string, uint32_t> name_to_id_;
};
