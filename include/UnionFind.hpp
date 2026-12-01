#pragma once

#include <vector>

// Part 1: CampusLink connected network groups.
// Implement both Quick Find and Weighted Quick Union with Path Compression.
// Communication-link directions are ignored in this part.
// No LLM use is allowed on this part.

// Quick Find stores the component identifier of each building directly.
class QuickFind {
public:
    // Creates n singleton components identified by 0 through n - 1.
    explicit QuickFind(int n)
        : id_(n), component_count_(n) {
        // TODO: Initialize id_[x] = x for every building x.
    }

    // Returns the component identifier of x in O(1) time.
    int find(int x) {
        // TODO
        (void)x;
        return -1;
    }

    // Changes every occurrence of id_[b] to id_[a].
    // Returns true if two distinct components were merged, false otherwise.
    bool unite(int a, int b) {
        // TODO
        (void)a;
        (void)b;
        return false;
    }

    // Returns whether a and b have the same component identifier.
    bool connected(int a, int b) {
        // TODO
        (void)a;
        (void)b;
        return false;
    }

    // Returns the number of buildings in x's component.
    int component_size(int x) {
        // TODO
        (void)x;
        return 0;
    }

    // Returns the current number of distinct components.
    int component_count() const {
        // TODO
        return 0;
    }

    // Provided read-only inspection interface. Do not modify.
    const std::vector<int>& ids() const {
        return id_;
    }

private:
    std::vector<int> id_;
    int component_count_;

    // You may add private helper methods below.
};

// Weighted Quick Union maintains rooted trees and compresses paths.
class UnionFind {
public:
    // Creates n singleton components identified by 0 through n - 1.
    explicit UnionFind(int n)
        : parent_(n), size_(n, 1), component_count_(n) {
        // TODO: Initialize parent_[x] = x for every building x.
    }

    // Returns x's root and makes every node on the searched path
    // point directly to that root.
    int find(int x) {
        // TODO
        return -1;
    }

    // Attaches the smaller tree to the larger tree. If sizes tie,
    // the root with the smaller identifier becomes the parent.
    // Returns true if a merge occurred, false if already connected.
    bool unite(int a, int b) {
        // TODO
        return false;
    }

    // Returns whether a and b have the same representative.
    bool connected(int a, int b) {
        // TODO
        return false;
    }

    // Returns the number of buildings in x's component.
    int component_size(int x) {
        // TODO
        return 0;
    }

    // Returns the current number of distinct components.
    int component_count() const {
        // TODO
        return 0;
    }

    // Provided read-only inspection interfaces. Do not modify.
    const std::vector<int>& parents() const {
        return parent_;
    }

    const std::vector<int>& sizes() const {
        return size_;
    }

private:
    std::vector<int> parent_;
    std::vector<int> size_;
    int component_count_;

    // You may add private helper methods below.
};
