// Part 2 driver: CampusLink directed communication graph.
// Do not modify this file. It is replaced with the original during grading.

#include <iostream>
#include <string>
#include <vector>

#include "../include/DirectedGraph.hpp"

// Prints a traversal's vertices in order, separated by single spaces.
static void print_order(const std::string& label,
                        const std::vector<int>& order) {
    std::cout << label << ":";

    for (int vertex : order) {
        std::cout << ' ' << vertex;
    }

    std::cout << '\n';
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    int q;

    if (!(std::cin >> n >> q)) {
        return 0;
    }

    DirectedGraph graph(n);

    for (int i = 0; i < q; ++i) {
        std::string command;
        std::cin >> command;

        if (command == "ADD") {
            int u;
            int v;
            std::cin >> u >> v;

            graph.add_edge(u, v);

        } else if (command == "BFS") {
            int s;
            std::cin >> s;

            print_order("BFS", graph.bfs(s));

        } else if (command == "DFS") {
            int s;
            std::cin >> s;

            print_order("DFS", graph.dfs(s));

        } else if (command == "REACH") {
            int u;
            int v;
            std::cin >> u >> v;

            std::cout << "REACH " << u << ' ' << v << ' '
                      << (graph.reachable(u, v) ? "YES" : "NO")
                      << '\n';

        } else if (command == "REVERSE_BFS") {
            int s;
            std::cin >> s;

            DirectedGraph reversed = graph.transpose();
            print_order("REVERSE_BFS", reversed.bfs(s));
        }
    }

    return 0;
}
