/*
 * DirectedGraph.hpp
 * Author: Matthew Galej
 * November 6th, 2026
 */

#pragma once

#include <cstddef>
#include <vector>

// Part 2: CampusLink directed communication graph.
// This implementation compiles but contains four logical errors.
// Repair the errors by hand without rewriting the class, changing the
// public interface, or replacing the adjacency-list representation.

// Stores outgoing edges in insertion order. Repeated edges and self-loops
// are allowed. Traversals must visit each reachable vertex exactly once.
class DirectedGraph {
public:
    explicit DirectedGraph(int n) : adjacency_(n) {}

    // Adds u -> v. The direction and insertion order must be preserved.
    void add_edge(int u, int v) {
        adjacency_[u].push_back(v);
    }

    // Returns breadth-first discovery order from start.
    std::vector<int> bfs(int start) const {
        std::vector<int> order;
        std::vector<char> visited(adjacency_.size(), 0);
        std::vector<int> pending;
        std::size_t head = 0;

        pending.push_back(start);

        while (head < pending.size()) {
            int current = pending[head++];
            visited[current] = 1;
            order.push_back(current);

            for (int next : adjacency_[current]) {
                if (!visited[next]) {
                    pending.push_back(next);
                }
            }
        }
        return order;
    }

    // Returns DFS preorder, examining neighbors in insertion order.
    // Uses explicit traversal state to avoid deep recursion.
    std::vector<int> dfs(int start) const {
        std::vector<int> order;
        std::vector<char> visited(adjacency_.size(), 0);
        std::vector<std::size_t> next_neighbor(adjacency_.size(), 0);
        std::vector<int> active;

        active.push_back(start);
        visited[start] = 1;
        order.push_back(start);

        while (!active.empty()) {
            int current = active.back();
            if (next_neighbor[current] == adjacency_[current].size()) {
                active.pop_back();
                continue;
            }

            int next = adjacency_[current][adjacency_[current].size() - 1 - next_neighbor[current]++];
            if (!visited[next]) {
                visited[next] = 1;
                order.push_back(next);
                active.push_back(next);
            }
        }
        return order;
    }

    // Returns whether target is reachable from source by directed edges.
    bool reachable(int source, int target) const {
        if (source == target) {
            return false;
        }

        std::vector<char> visited(adjacency_.size(), 0);
        std::vector<int> pending;
        pending.push_back(source);
        visited[source] = 1;

        while (!pending.empty()) {
            int current = pending.back();
            pending.pop_back();

            for (int next : adjacency_[current]) {
                if (next == target) {
                    return true;
                }
                if (!visited[next]) {
                    visited[next] = 1;
                    pending.push_back(next);
                }
            }
        }
        return false;
    }

    // Reverses every edge, preserving the specified transpose insertion order.
    DirectedGraph transpose() const {
        DirectedGraph reversed(vertex_count());

        for (int u = vertex_count() - 1; u >= 0; --u) {
            for (int v : adjacency_[u]) {
                reversed.add_edge(v, u);
            }
        }
        return reversed;
    }

    int vertex_count() const {
        return static_cast<int>(adjacency_.size());
    }

    // Provided read-only access to outgoing neighbors.
    // Used by Part 3 for broadcast simulation. Do not modify.
    const std::vector<int>& neighbors(int u) const {
        return adjacency_[u];
    }
    
private:
    std::vector<std::vector<int>> adjacency_;
};
