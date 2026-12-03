*RCAC SHARE LINK*: https://genai.rcac.purdue.edu/s/57b7b273-3206-4ec0-8587-25a78ca65a78

*MODEL NAME*: GPT-OSS 120B

CODE SNIPPET:
```
// Huffman Broadcast Compressor – Part 4
// Allowed headers only: <algorithm>, <cstddef>, <iostream>, <string>, <vector>

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <string>
#include <vector>

//
//  Node – a vertex of the Huffman tree.
//  For leaves: symbol holds the character, left/right are nullptr.
//  For internal nodes: symbol is unused, left/right point to children.
//  minSymbol is the smallest character (by ASCII) in the subtree and is
//  used only for deterministic tie‑breaking when frequencies are equal.
// -------------------------------------------------------------------------
struct Node {
    char        symbol;      // valid only for leaves
    std::size_t freq;        // total frequency of the subtree
    char        minSymbol;   // smallest ASCII symbol in the subtree
    Node*       left;
    Node*       right;

    // Constructor for leaf
    Node(char s, std::size_t f)
        : symbol(s), freq(f), minSymbol(s), left(nullptr), right(nullptr) {}

    // Constructor for internal node
    Node(Node* l, Node* r)
        : symbol(0),
          freq(l->freq + r->freq),
          minSymbol(std::min(l->minSymbol, r->minSymbol)),
          left(l),
          right(r) {}
};

//
//  MinHeap – a binary min‑heap storing pointers to Node.
//  Order: lower frequency first; if equal, lower minSymbol first.
// -------------------------------------------------------------------------
class MinHeap {
public:
    MinHeap() = default;

    // Insert a node pointer.
    void push(Node* n) {
        heap_.push_back(n);
        sift_up(heap_.size() - 1);
    }

    // Return the smallest node (without removing).
    Node* top() const { return heap_.front(); }

    // Remove and return the smallest node.
    Node* pop() {
        Node* minNode = heap_.front();
        heap_[0] = heap_.back();
        heap_.pop_back();
        if (!heap_.empty())
            sift_down(0);
        return minNode;
    }

    std::size_t size() const { return heap_.size(); }
    bool empty() const { return heap_.empty(); }

private:
    std::vector<Node*> heap_;

    // Comparator for the min‑heap (higher == lower priority)
    static bool higher(const Node* a, const Node* b) {
        if (a->freq != b->freq) return a->freq > b->freq;
        return a->minSymbol > b->minSymbol;
    }

    void sift_up(std::size_t idx) {
        while (idx > 0) {
            std::size_t parent = (idx - 1) / 2;
            if (!higher(heap_[parent], heap_[idx])) break;
            std::swap(heap_[parent], heap_[idx]);
            idx = parent;
        }
    }

    void sift_down(std::size_t idx) {
        const std::size_t n = heap_.size();
        while (true) {
            std::size_t left  = idx * 2 + 1;
            std::size_t right = idx * 2 + 2;
            std::size_t smallest = idx;

            if (left < n && higher(heap_[smallest], heap_[left]))
                smallest = left;
            if (right < n && higher(heap_[smallest], heap_[right]))
                smallest = right;

            if (smallest == idx) break;
            std::swap(heap_[idx], heap_[smallest]);
            idx = smallest;
        }
    }
};

//
//  HuffmanCodec – encapsulates the current tree, the codebook and statistics.
// -------------------------------------------------------------------------
class HuffmanCodec {
public:
    HuffmanCodec()
        : root_(nullptr), lastMessageLength_(0), encodedBits_(0), codebook_(27) {}

    ~HuffmanCodec() { clear_tree(); }

    // -----------------------------------------------------------------
    // BUILD text
    // -----------------------------------------------------------------
    void build(const std::string& text) {
        clear_tree();
        std::fill(codebook_.begin(), codebook_.end(), "");

        // 1. Count frequencies for the 27 allowed symbols (A‑Z and '_')
        const std::size_t SIGMA = 27;
        std::vector<std::size_t> freq(SIGMA, 0);
        for (char ch : text) {
            ++freq[symbol_index(ch)];
        }

        // 2. Create leaf nodes and push them onto the heap
        MinHeap heap;
        std::size_t distinct = 0;
        for (std::size_t i = 0; i < SIGMA; ++i) {
            if (freq[i] == 0) continue;
            ++distinct;
            char sym = index_symbol(i);
            Node* leaf = new Node(sym, freq[i]);
            heap.push(leaf);
        }

        // Edge case: single distinct symbol – heap already has one node.
        if (heap.size() == 1) {
            root_ = heap.pop();
        } else {
            // 3. Repeatedly combine two smallest nodes
            while (heap.size() > 1) {
                Node* a = heap.pop();   // smallest (or tie‑broken)
                Node* b = heap.pop();   // second smallest
                // First extracted node becomes left child (bit 0)
                Node* parent = new Node(a, b);
                heap.push(parent);
            }
            root_ = heap.pop(); // final root
        }

        // 4. Build the codebook (symbol → binary string)
        if (root_) {
            if (root_->left == nullptr && root_->right == nullptr) {
                // Single‑symbol tree – assign code "0"
                codebook_[symbol_index(root_->symbol)] = "0";
                encodedBits_ = static_cast<std::size_t>(text.size()) * 1;
            } else {
                std::string path;
                dfs_build_codes(root_, path);
                // Compute total encoded bits using frequencies and code lengths
                encodedBits_ = 0;
                for (std::size_t i = 0; i < SIGMA; ++i) {
                    if (freq[i] == 0) continue;
                    encodedBits_ += freq[i] * codebook_[i].size();
                }
            }
        }

        lastMessageLength_ = text.size();

        // Required output
        std::cout << "BUILT symbols=" << distinct
                  << " length=" << text.size() << "\n";
    }

    // -----------------------------------------------------------------
    // CODES
    // -----------------------------------------------------------------
    void print_codes() const {
        std::size_t distinct = 0;
        for (char c = 'A'; c <= 'Z'; ++c) {
            if (!codebook_[symbol_index(c)].empty()) ++distinct;
        }
        if (!codebook_[symbol_index('_')].empty()) ++distinct;

        std::cout << "CODES " << distinct << "\n";

        // Output in increasing ASCII order
        for (char c = 'A'; c <= 'Z'; ++c) {
            const std::string& code = codebook_[symbol_index(c)];
            if (!code.empty())
                std::cout << c << " " << code << "\n";
        }
        const std::string& underscoreCode = codebook_[symbol_index('_')];
        if (!underscoreCode.empty())
            std::cout << '_' << " " << underscoreCode << "\n";
    }

    // -----------------------------------------------------------------
    // ENCODE text
    // -----------------------------------------------------------------
    void encode(const std::string& text) const {
        std::string bits;
        bits.reserve(text.size() * 4); // heuristic reservation
        for (char ch : text) {
            bits += codebook_[symbol_index(ch)];
        }
        std::cout << "ENCODED " << bits << "\n";
    }

    // -----------------------------------------------------------------
    // DECODE bits
    // -----------------------------------------------------------------
    void decode(const std::string& bits) const {
        std::string result;
        if (!root_) {
            std::cout << "DECODED \n";
            return;
        }

        // Single‑symbol tree (root is a leaf)
        if (root_->left == nullptr && root_->right == nullptr) {
            result.assign(bits.size(), root_->symbol);
            std::cout << "DECODED " << result << "\n";
            return;
        }

        const Node* cur = root_;
        for (char b : bits) {
            cur = (b == '0') ? cur->left : cur->right;
            if (cur->left == nullptr && cur->right == nullptr) {
                result.push_back(cur->symbol);
                cur = root_;
            }
        }
        std::cout << "DECODED " << result << "\n";
    }

    // -----------------------------------------------------------------
    // STATS
    // -----------------------------------------------------------------
    void stats() const {
        std::size_t originalBits = lastMessageLength_ * 8;
        std::cout << "STATS original_bits=" << originalBits
                  << " encoded_bits=" << encodedBits_ << "\n";
    }

private:
    Node* root_;
    std::size_t lastMessageLength_;          // length of the most recent BUILD text
    std::size_t encodedBits_;                // total bits after encoding that text
    std::vector<std::string> codebook_;      // index 0‑25 = A‑Z, 26 = '_' (code strings)

    // Helper: delete the current tree recursively.
    void clear_tree() {
        delete_subtree(root_);
        root_ = nullptr;
    }

    void delete_subtree(Node* n) {
        if (!n) return;
        delete_subtree(n->left);
        delete_subtree(n->right);
        delete n;
    }

    // DFS to fill the codebook.
    void dfs_build_codes(Node* n, std::string& path) {
        if (!n) return;
        if (n->left == nullptr && n->right == nullptr) {
            // Leaf – store the path as the code for this symbol
            codebook_[symbol_index(n->symbol)] = path;
            return;
        }
        // Left child → add '0'
        path.push_back('0');
        dfs_build_codes(n->left, path);
        path.pop_back();

        // Right child → add '1'
        path.push_back('1');
        dfs_build_codes(n->right, path);
        path.pop_back();
    }

    // Convert a character to an index (0‑25 for A‑Z, 26 for '_')
    static std::size_t symbol_index(char c) {
        return (c == '_') ? 26u : static_cast<std::size_t>(c - 'A');
    }

    // Convert an index back to its character.
    static char index_symbol(std::size_t idx) {
        return (idx == 26) ? '_' : static_cast<char>('A' + idx);
    }
};

//
//  Main driver – reads commands and forwards them to HuffmanCodec.
// -------------------------------------------------------------------------
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int q;
    if (!(std::cin >> q)) return 0;
    std::string dummy;
    std::getline(std::cin, dummy); // consume newline after q

    HuffmanCodec codec;

    for (int i = 0; i < q; ++i) {
        std::string line;
        std::getline(std::cin, line);
        if (line.empty()) {
            --i;               // ignore stray blank lines
            continue;
        }

        // Split command and argument
        std::size_t spacePos = line.find(' ');
        std::string cmd = (spacePos == std::string::npos) ? line
                                                          : line.substr(0, spacePos);
        std::string arg = (spacePos == std::string::npos) ? ""
                                                          : line.substr(spacePos + 1);

        if (cmd == "BUILD") {
            codec.build(arg);
        } else if (cmd == "CODES") {
            codec.print_codes();
        } else if (cmd == "ENCODE") {
            codec.encode(arg);
        } else if (cmd == "DECODE") {
            codec.decode(arg);
        } else if (cmd == "STATS") {
            codec.stats();
        }
        // No other commands exist for Part 4.
    }

    return 0;
}
```