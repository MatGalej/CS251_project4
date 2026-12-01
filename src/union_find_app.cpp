// Part 1 driver: Union-Find campus network groups.
// Do not modify this file. It is replaced with the original during grading.

#include <iostream>
#include <string>

#include "../include/UnionFind.hpp"

// Process commands using either QuickFind or UnionFind.
template <typename T>
void process_commands(T& uf, int q) {
    for (int i = 0; i < q; ++i) {
        std::string command;
        std::cin >> command;

        if (command == "UNION") {
            int a;
            int b;
            std::cin >> a >> b;

            bool merged = uf.unite(a, b);
            std::cout << "UNION " << a << ' ' << b << ' '
                      << (merged ? "merged" : "already") << '\n';

        } else if (command == "FIND") {
            int x;
            std::cin >> x;

            std::cout << "FIND " << x << ' '
                      << uf.find(x) << '\n';

        } else if (command == "CONNECTED") {
            int a;
            int b;
            std::cin >> a >> b;

            std::cout << "CONNECTED " << a << ' ' << b << ' '
                      << (uf.connected(a, b) ? "YES" : "NO") << '\n';

        } else if (command == "SIZE") {
            int x;
            std::cin >> x;

            std::cout << "SIZE " << x << ' '
                      << uf.component_size(x) << '\n';

        } else if (command == "COUNT") {
            std::cout << "COUNT "
                      << uf.component_count() << '\n';
        }
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    int q;
    std::string mode;

    if (!(std::cin >> n >> q >> mode)) {
        return 0;
    }

    if (mode == "QUICK_FIND") {
        QuickFind uf(n);
        process_commands(uf, q);

    } else if (mode == "WEIGHTED") {
        UnionFind uf(n);
        process_commands(uf, q);
    }

    return 0;
}
