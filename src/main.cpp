#include "Graph.hpp"
#include "Partitioner.hpp"
#include "Scheduler.hpp"
#include <iostream>

int main() {
    std::cout << "====================================================\n";
    std::cout << "  EmuCut-Core: Emulator Compiler Partition & Sched   \n";
    std::cout << "====================================================\n";

    NetlistGraph circuit;

    uint32_t in_a = circuit.add_node("A[0]", GateType::INPUT);
    uint32_t in_b = circuit.add_node("B[0]", GateType::INPUT);
    uint32_t in_c = circuit.add_node("C[0]", GateType::INPUT);

    uint32_t g1 = circuit.add_node("G1_AND", GateType::AND);
    uint32_t g2 = circuit.add_node("G2_OR",  GateType::OR);
    uint32_t g3 = circuit.add_node("G3_XOR", GateType::XOR);
    uint32_t out = circuit.add_node("Y_OUT", GateType::OUTPUT);

    circuit.add_wire(in_a, g1);
    circuit.add_wire(in_b, g1);
    circuit.add_wire(in_b, g2);
    circuit.add_wire(in_c, g2);
    circuit.add_wire(g1, g3);
    circuit.add_wire(g2, g3);
    circuit.add_wire(g3, out);

    std::cout << "[Info] Netlist Loaded: " << circuit.size() << " primitives.\n";

    Scheduler scheduler(circuit);
    int max_depth = scheduler.compute_levels();
    std::cout << "[Compile Phase 1] Logic Depth: " << max_depth << "\n";

    scheduler.parallel_schedule_validation(2);

    Partitioner partitioner(circuit);
    partitioner.run_bipartition();

    std::cout << "[Compile Phase 2] Cut Size: " << partitioner.calculate_cut_size() << " wires\n";

    std::cout << "\nMapping Results:\n";
    for (const auto& node : circuit.nodes()) {
        std::cout << "  Node [" << node->name << "] -> Core " << node->partition 
                  << " | Level " << node->level << "\n";
    }

    std::cout << "\nBuild and Partitioning Complete.\n";
    return 0;
}
