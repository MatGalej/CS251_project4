/*
 * UnionFind.hpp
 * Author: Matthew Galej
 * December 4th, 2026
 */

#pragma once

#include <vector>

using namespace std;

class QuickFind {
public:

    /*
     * This constructor, given the number of elements n, constructs a QuickFind object. It does so by initializing
     * an id_ vector to a size of n, and creating singleton elements for each n. It also initializes a component_count
     * size equal to n.
     */

    explicit QuickFind(int n) : id_(n), component_count_(n) {
        for (int i = 0; i < n; i++) {
            id_[i] = i;
        }
    } // QuickFind()

    /*
     * This function, given a component index x, RETURNS the components identifier
     * by calling id_[x].
     */

    int find(int x) {
        return id_[x];
    } // find()

    /*
     * This function, given element indices a and b, is used to merge 2 sets together. It does so by first
     * getting the identifier idp and idq. EXITS if idp == idq. For each element in id_, if that element
     * matches the identifier associated with b, the element identifier is set to a's identifier. RETURNS true
     * if a union was performed, and false otherwise.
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
    } // unite()

    /*
     * This function, element indices a and b, is used to check if 2 parents are connected by a parent
     * component identifier. It does so by invoking find() for a and b, and seeing if there values match. RETURNS true
     * if the parent component identifiers of a and b match, and false otherwise.
     */

    bool connected(int a, int b) {
        return find(a) == find(b);
    } // connected()

    /*
     * This function, given a component index x, is used to count the # of components associated to x. It does so via
     * iterating through id_, and checking if id[i] == id[x]. Returns an int representing the # of components
     * associated to x.
     */

    int component_size(int x) {
        int comp_count = 0;
        for (int i = 0; i < id_.size(); i++) {
            if (id_[i] == id_[x]) {
                comp_count++;
            }
        }
        return comp_count;
    } // component_size()

    // Getter Functions for the private variables
    int component_count() const {
        return component_count_;
    } // component_count()

    const vector<int>& ids() const {
        return id_;
    } // ids()

private:
    vector<int> id_;
    int component_count_;
};

class UnionFind {
public:
    /*
     * This constructor, given the number of elements n, constructs a UnionFind object. It does so by initializing
     * a parent_ vector to a size of n, and creating singleton elements for each n. It also initializes a
     * component_count size equal to n.
     */

    explicit UnionFind(int n)
        : parent_(n), size_(n, 1), component_count_(n) {
        for (int i = 0; i < n; i++) {
            parent_[i] = i;
        }
    } // UnionFind()

    /*
     * This function, given a component index x, is used to find the root element of a component x via recursive
     * calls. For every element along the path that is not the root, we set its parent to be the root that is found,
     * thereby performing path compression. RETURNS an int representing the index to the root element for the set.
     */

    int find(int x) {
        if (parent_[x] == x) {
            return x;
        }
        return parent_[x] = find(parent_[x]);
    } // find()

    /*
     * This function, element indices a and b, performs a union of the 2 sets, given that a != b.
     * It does so by finding the root elements of the provided element sets, and sets the parent of the smaller set
     * to be that of the larger sets root, based on the size_ array. Updates the respective size_ after a union, and
     * decreases the unique component count by 1 after the union. RETURNS true if a union was performed, and false
     * otherwise.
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
    } // unite()

    /*
     * This function, element indices a and b, is used to check if the elements share the same root element. It does so
     * via invoking the find() method, and checking if the returned values match each other. RETURNS true if a and b
     * share the same root element, and false otherwise.
     */

    bool connected(int a, int b) {
        return find(a) == find(b);
    } // connected()

    /*
     * This function, given an element index x, is used to identify the number of elements associated with the
     * element x's root element. It does so via finding the root with find(), then querying the size_ array to find
     * the component count. RETURNS an int representing the component count for the input elements root element.
     */

    int component_size(int x) {
        int root_idx = find(x);
        return size_[root_idx];
    } // component_size()

    // Getter functions for the private variables
    int component_count() const {
        return component_count_;
    } // component_count()

    const vector<int>& parents() const {
        return parent_;
    } // parents()

    const vector<int>& sizes() const {
        return size_;
    } // size()

private:
    vector<int> parent_;
    vector<int> size_;
    int component_count_;
};
