// Part 3 driver: CampusLink communication network analyzer.
// Do not modify this file. It is replaced with the original during grading.

#include <iostream>
#include <string>
#include <vector>

#include "../include/NetworkAnalyzer.hpp"

// Prints broadcast reception times in the required format.
static void print_times(const std::vector<int>& times) {
    std::cout << '[';

    for (std::size_t i = 0; i < times.size(); ++i) {
        if (i > 0) {
            std::cout << ',';
        }
        std::cout << times[i];
    }

    std::cout << "]\n";
}

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int n;
    int q;

    if (!(std::cin >> n >> q)) {
        return 0;
    }

    NetworkAnalyzer network(n);

    for (int i = 0; i < q; ++i) {
        std::string command;
        std::cin >> command;

        if (command == "ADD") {
            int u;
            int v;
            std::cin >> u >> v;

            network.add_link(u, v);

        } else if (command == "WEAK") {
            int u;
            int v;
            std::cin >> u >> v;

            std::cout << "WEAK u=" << u
                      << " v=" << v
                      << " result="
                      << (network.weakly_connected(u, v) ? "YES" : "NO")
                      << '\n';

        } else if (command == "REACH") {
            int u;
            int v;
            std::cin >> u >> v;

            std::cout << "REACH u=" << u
                      << " v=" << v
                      << " result="
                      << (network.can_reach(u, v) ? "YES" : "NO")
                      << '\n';

        } else if (command == "STRONG") {
            std::cout << "STRONG result="
                      << (network.strongly_connected() ? "YES" : "NO")
                      << '\n';

        } else if (command == "BROADCAST") {
            int source;
            std::cin >> source;

            std::cout << "BROADCAST source=" << source
                      << " times=";
            print_times(network.broadcast_times(source));

        } else if (command == "MULTI_BROADCAST") {
            int k;
            std::cin >> k;

            std::vector<int> sources(k);

            for (int j = 0; j < k; ++j) {
                std::cin >> sources[j];
            }

            std::cout << "MULTI_BROADCAST sources=" << k
                      << " times=";
            print_times(network.multi_source_broadcast(sources));
        }
    }

    return 0;
}
