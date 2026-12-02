/*
 * UnionFind.hpp
 * Author: Matthew Galej
 * December 4th, 2026
 */

#pragma once

#include <vector>

using namespace std;

// Quick Find stores the component identifier of each building directly.
class QuickFind {
public:

    // Creates n singleton components identified by 0 through n - 1.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    explicit QuickFind(int n) : id_(n), component_count_(n) {
        for (int i = 0; i < n; i++) {
            id_[i] = i;
        }
    }

    // Returns the component identifier of x in O(1) time.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    int find(int x) {
        return id_[x];
    }

    // Changes every occurrence of id_[b] to id_[a].
    // Returns true if two distinct components were merged, false otherwise.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    bool unite(int a, int b) { // Where p = a, q = b
        int idp = find(a);
        int idq = find(b);

        if (idp == idq) {
            return false;
        }

        for (int i = 0; i < id_.size(); i++) {
            if (id_[i] == idq) {
                id_[i] = idp;
            }
        }
        component_count_--;
        return true;
    }

    // Returns whether a and b have the same component identifier.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    bool connected(int a, int b) {
        return find(a) == find(b);
    }

    // Returns the number of buildings in x's component.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    int component_size(int x) {
        int comp_count = 0;
        for (int i = 0; i < id_.size(); i++) {
            if (id_[i] == id_[x]) {
                comp_count++;
            }
        }
        return comp_count;
    }

    // Getter Functions for the private variables
    // Returns the current number of distinct components.
    int component_count() const {
        return component_count_;
    }

    // Provided read-only inspection interface. Do not modify.
    const vector<int>& ids() const {
        return id_;
    }

private:
    vector<int> id_;
    int component_count_;

    // You may add private helper methods below.
};

// Weighted Quick Union maintains rooted trees and compresses paths.
class UnionFind {
public:
    // Creates n singleton components identified by 0 through n - 1.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    explicit UnionFind(int n)
        : parent_(n), size_(n, 1), component_count_(n) {
        for (int i = 0; i < n; i++) {
            parent_[i] = i;
        }
    }

    // Returns x's root and makes every node on the searched path
    // point directly to that root.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    int find(int x) {
        if (parent_[x] == x) {
            return x;
        }
        return parent_[x] = find(parent_[x]);
    }

    // Attaches the smaller tree to the larger tree. If sizes tie,
    // the root with the smaller identifier becomes the parent.
    // Returns true if a merge occurred, false if already connected.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    bool unite(int a, int b) {
        int idp = find(a);
        int idq = find(b);

        if (idp == idq) {
            return false;
        }

        if ((size_[idp] < size_[idq]) || ((size_[idp] == size_[idq]) && (idq < idp))) {
            parent_[idp] = idq;
            size_[idq] += size_[idp];
        } else {
            parent_[idq] = idp;
            size_[idp] += size_[idq];
        }

        component_count_--;
        return true;
    }

    // Returns whether a and b have the same representative.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    bool connected(int a, int b) {
        return find(a) == find(b);
    }

    // Returns the number of buildings in x's component.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    int component_size(int x) {
        int root_idx = find(x);
        return size_[root_idx];
    }

    // Returns the current number of distinct components.
    /*
     * FUNCTION DESCRIPTION HERE
     */

    int component_count() const {
        return component_count_;
    }

    // Getter Functions for the private variables
    const vector<int>& parents() const {
        return parent_;
    }

    const vector<int>& sizes() const {
        return size_;
    }

private:
    vector<int> parent_;
    vector<int> size_;
    int component_count_;
};
