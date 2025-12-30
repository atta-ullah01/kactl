class Trie {
private:
    class TrieNode {
    public:
        TrieNode* children[2];
        int max_idx;

        TrieNode() {
            children[0] = children[1] = nullptr;
            max_idx = -1;
        }
    };

    TrieNode* root;

public:
    Trie() {
        root = new TrieNode();
    }

    void insert(int num, int idx, int le) {
        TrieNode* node = root;
        for (int i = 31; i >= le; --i) {
            int bit = (num >> i) & 1;
            if (node->children[bit] == nullptr) {
                node->children[bit] = new TrieNode();
            }
            node = node->children[bit];
            if (i == le)
                node->max_idx = std::max(node->max_idx, idx);
        }
    }

    int query(int num) {
        TrieNode* node = root;
        int max_idx = -1;
        for (int i = 31; i >= 0; --i) {
            int bit = (num >> i) & 1;
            if (node->children[bit] == nullptr) {
                break;
            }
            node = node->children[bit];
            max_idx = std::max(max_idx, node->max_idx);
        }
        return max_idx;
    }
};
