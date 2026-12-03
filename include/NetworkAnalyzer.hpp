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

    /*
     * This function, given nodes u and v, is used to describe a link in the network. graph_ is used to represent
     * a directed edge, whereas groups_ represents a undirected edge via unionFind.
     */

    void add_link(int u, int v) {
        graph_.add_edge(u, v);
        groups_.unite(u,v);
    } // add_link()

    /*
     * This function, given nodes u and v, is used to check if both nodes can reach each other without regard for
     * direction. It does so via invoking UnionFind::connected(). RETURNS true if u and v can reach each other in the
     * network, and false otherwise.
     */

    bool weakly_connected(int u, int v) {
        return groups_.connected(u,v);
    } // weakly_connected()

    /*
     * This function, given nodes u and v, is used to check if both nodes can reach each other *with* regard for
     * direction. It does so via invoking DirectedGraph::reachable(). RETURNS true if u and v can reach each other
     * in the network, and false otherwise.
     */

    bool can_reach(int u, int v) const {
        return graph_.reachable(u, v);
    } // can_reach()

    /*
     * This function is used to check if all nodes in the network can reach all other nodes in the network. It does so
     * using the Kosaraju implementation. It does so by running a dfs search on the starting node for the graph (G),
     * then transposing the graph (G'), and performing dfs. If the visited counts of G and G' equal the # of nodes in
     * the graph, RETURN true, and false otherwise.
     */

    bool strongly_connected() const {
        vector<int> visited_nodes_G = graph_.dfs(0);
        vector<int> visited_nodes_G_prime = graph_.transpose().dfs(0);
        return ((visited_nodes_G.size() == graph_.vertex_count())
            && (visited_nodes_G_prime.size() == graph_.vertex_count()));
    } // strongly_connected()

    /*
     * This function, given a source node, is used to check the broadcast time for the network from the source.
     * It initializes a time vector with all values -1. For each node reachable by bfs, we examine its neighbors, and
     * if not already visited, assign it a time of the source node time + 1. RETURNS a vector representing the time
     * for the broadcast to reach the given node from the source.
     */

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

    /*
     * This function, given a source node vector, is used to check the broadcast time to a particular node, given that
     * the source may be from multiple nodes. Each source is given a time zero and is placed in the queue to process.
     * Standard bfs is then run from there, and for a non-visited neighboor, assigned a broadcast time of the source
     * time. RETURNS a vector representing the time for the broadcast to reach the given node from the source.
     */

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
