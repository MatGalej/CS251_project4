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

    /*
     * This function, given
     */

    void add_link(int u, int v) {
        graph_.add_edge(u, v);
        groups_.unite(u,v);
    } // add_link()

    // Returns whether u and v belong to the same component when
    // all communication-link directions are ignored.
    // Must use UnionFind::connected.
    bool weakly_connected(int u, int v) {
        return groups_.connected(u,v);
    } // weakly_connected()

    // Returns whether v is reachable from u by following
    // directed communication links.
    // Must use the graph's reachability operation.
    bool can_reach(int u, int v) const {
        return graph_.reachable(u, v);
    } // can_reach()

    // Returns whether every building can reach every other building
    // by following directed communication links.
    // Must take O(n + m) time or better.
    bool strongly_connected() const {
        vector<int> visited_nodes_G = graph_.dfs(0);
        vector<int> visited_nodes_G_prime = graph_.transpose().dfs(0);
        return ((visited_nodes_G.size() == graph_.vertex_count())
            && (visited_nodes_G_prime.size() == graph_.vertex_count()));
    } // strongly_connected()

    // Returns the earliest time each building receives an alert
    // originating from source. Unreachable buildings have time -1.
    // Must use BFS and take O(n + m) time.
    vector<int> broadcast_times(int source) const {
        vector<int> reachable_nodes = graph_.bfs(source);
        vector<int> times(graph_.vertex_count(), -1);

        times[source] = 0;
        for (int v : reachable_nodes) {
            vector<int> neighbours = graph_.neighbors(v);

            for (int n : neighbours) {
                times[n] = (times[n] == -1) ? times[v] + 1 : times[n];
            }
        }

        return times;
    } // broadcast_times()

    // Returns the earliest time each building receives an alert
    // from any of the simultaneous sources.
    // Duplicate sources must not affect the result.
    // Must use multi-source BFS and take O(n + m + k) time.
    vector<int> multi_source_broadcast(
        const vector<int>& sources) const {
        vector<int> times(graph_.vertex_count(), -1);
        vector<int> pending;
        size_t head = 0;

        for (int s : sources) {
            if (times[s] == -1) {
                pending.push_back(s);
                times[s] = 0;
            }
        }

        while (head < pending.size()) {
            int current = pending[head++];
            for (int next : graph_.neighbors(current)) {
                if (times[next] == -1) {
                    pending.push_back(next);
                    times[next] = times[current] + 1;
                }
            }
        }

        return times;
    } // multi_source_broadcast()

private:
    UnionFind groups_;
    DirectedGraph graph_;
};
