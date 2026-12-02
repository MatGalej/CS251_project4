/*
 * NetworkAnalyzer.hpp
 * Author: Matthew Galej
 * December 4th, 2026
 */

#pragma once

#include <vector>

#include "DirectedGraph.hpp"
#include "UnionFind.hpp"

using namespace std;

// Part 3: CampusLink communication network analyzer.
// The Part 1 UnionFind maintains weakly connected components.
// The Part 2 DirectedGraph maintains directed communication links.

class NetworkAnalyzer {
public:
    explicit NetworkAnalyzer(int n)
        : groups_(n), graph_(n) {}

    // Adds a directed link u -> v to the graph and merges u and v
    // in Union-Find, ignoring the direction of the link.
    void add_link(int u, int v) {
        graph_.add_edge(u, v);
        groups_.unite(u,v);
    }

    // Returns whether u and v belong to the same component when
    // all communication-link directions are ignored.
    // Must use UnionFind::connected.
    bool weakly_connected(int u, int v) {
        return groups_.connected(u,v);
    }

    // Returns whether v is reachable from u by following
    // directed communication links.
    // Must use the graph's reachability operation.
    bool can_reach(int u, int v) const {
        return graph_.reachable(u, v);
    }

    // Returns whether every building can reach every other building
    // by following directed communication links.
    // Must take O(n + m) time or better.
    bool strongly_connected() const {
        vector<int> visited_nodes_G = graph_.dfs(0);
        vector<int> visited_nodes_G_prime = graph_.transpose().dfs(0);
        return ((visited_nodes_G.size() == graph_.vertex_count())
            && (visited_nodes_G_prime.size() == graph_.vertex_count()));
    }

    // Returns the earliest time each building receives an alert
    // originating from source. Unreachable buildings have time -1.
    // Must use BFS and take O(n + m) time.
    vector<int> broadcast_times(int source) const {
        vector<int> visited_nodes = graph_.bfs(source);
        vector<int> times = {};

        // TODO: Add comparison logic here

        return times;
    }

    // Returns the earliest time each building receives an alert
    // from any of the simultaneous sources.
    // Duplicate sources must not affect the result.
    // Must use multi-source BFS and take O(n + m + k) time.
    vector<int> multi_source_broadcast(
        const vector<int>& sources) const {
        // TODO
        return {};
    }

private:
    UnionFind groups_;
    DirectedGraph graph_;

    // You may add private helper methods below.
};
