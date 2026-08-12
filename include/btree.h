#ifndef BTREE_H
#define BTREE_H

#include <cstddef>
#include <functional>
#include <memory>
#include <vector>

template <typename Key, typename Value, std::size_t MinDegree = 3>
class BTree {
    static_assert(MinDegree >= 2, "B-tree minimum degree must be >= 2");

    struct Node {
        bool leaf = true;
        std::vector<Key> keys;
        std::vector<Value> values;
        std::vector<std::unique_ptr<Node>> children;

        explicit Node(bool isLeaf)
            : leaf(isLeaf) {}
    };

public:
    BTree() : root_(std::make_unique<Node>(true)) {}

    void insert(const Key &key, const Value &value) {
        if (root_->keys.size() == 2 * MinDegree - 1) {
            auto newRoot = std::make_unique<Node>(false);
            newRoot->children.push_back(std::move(root_));
            splitChild(*newRoot, 0);
            root_ = std::move(newRoot);
        }

        insertNonFull(*root_, key, value);
    }

    Value *find(const Key &key) {
        return findNode(*root_, key);
    }

    const Value *find(const Key &key) const {
        return findNode(*root_, key);
    }

    bool erase(const Key &key) {
        // Minimal B-tree implementation: rebuild without the matching key.
        std::vector<std::pair<Key, Value>> entries;
        collect(*root_, entries);

        bool removed = false;
        BTree replacement;

        for (const auto &entry : entries) {
            if (entry.first == key) {
                removed = true;
            } else {
                replacement.insert(entry.first, entry.second);
            }
        }

        if (removed) {
            root_ = std::move(replacement.root_);
        }

        return removed;
    }

    std::size_t size() const {
        std::size_t count = 0;
        countEntries(*root_, count);
        return count;
    }

private:
    std::unique_ptr<Node> root_;

    static void splitChild(Node &parent, std::size_t index) {
        Node &full = *parent.children[index];
        auto right = std::make_unique<Node>(full.leaf);

        const Key promotedKey = full.keys[MinDegree - 1];
        const Value promotedValue = full.values[MinDegree - 1];

        for (std::size_t i = MinDegree; i < full.keys.size(); ++i) {
            right->keys.push_back(full.keys[i]);
            right->values.push_back(full.values[i]);
        }

        if (!full.leaf) {
            for (std::size_t i = MinDegree; i < full.children.size(); ++i) {
                right->children.push_back(std::move(full.children[i]));
            }
            full.children.resize(MinDegree);
        }

        full.keys.resize(MinDegree - 1);
        full.values.resize(MinDegree - 1);

        parent.children.insert(
            parent.children.begin() + static_cast<std::ptrdiff_t>(index + 1),
            std::move(right)
        );

        parent.keys.insert(
            parent.keys.begin() + static_cast<std::ptrdiff_t>(index),
            promotedKey
        );

        parent.values.insert(
            parent.values.begin() + static_cast<std::ptrdiff_t>(index),
            promotedValue
        );
    }

    static void insertNonFull(Node &node, const Key &key, const Value &value) {
        std::size_t i = node.keys.size();

        if (node.leaf) {
            while (i > 0 && key < node.keys[i - 1]) {
                --i;
            }

            if (i < node.keys.size() && node.keys[i] == key) {
                node.values[i] = value;
                return;
            }

            node.keys.insert(
                node.keys.begin() + static_cast<std::ptrdiff_t>(i),
                key
            );

            node.values.insert(
                node.values.begin() + static_cast<std::ptrdiff_t>(i),
                value
            );

            return;
        }

        while (i > 0 && key < node.keys[i - 1]) {
            --i;
        }

        if (i < node.keys.size() && node.keys[i] == key) {
            node.values[i] = value;
            return;
        }

        if (node.children[i]->keys.size() == 2 * MinDegree - 1) {
            splitChild(node, i);

            if (key > node.keys[i]) {
                ++i;
            } else if (key == node.keys[i]) {
                node.values[i] = value;
                return;
            }
        }

        insertNonFull(*node.children[i], key, value);
    }

    static Value *findNode(Node &node, const Key &key) {
        std::size_t i = 0;

        while (i < node.keys.size() && key > node.keys[i]) {
            ++i;
        }

        if (i < node.keys.size() && key == node.keys[i]) {
            return &node.values[i];
        }

        if (node.leaf) {
            return nullptr;
        }

        return findNode(*node.children[i], key);
    }

    static const Value *findNode(const Node &node, const Key &key) {
        std::size_t i = 0;

        while (i < node.keys.size() && key > node.keys[i]) {
            ++i;
        }

        if (i < node.keys.size() && key == node.keys[i]) {
            return &node.values[i];
        }

        if (node.leaf) {
            return nullptr;
        }

        return findNode(*node.children[i], key);
    }

    static void collect(
        const Node &node,
        std::vector<std::pair<Key, Value>> &entries
    ) {
        for (std::size_t i = 0; i < node.keys.size(); ++i) {
            if (!node.leaf) {
                collect(*node.children[i], entries);
            }

            entries.emplace_back(node.keys[i], node.values[i]);
        }

        if (!node.leaf) {
            collect(*node.children.back(), entries);
        }
    }

    static void countEntries(const Node &node, std::size_t &count) {
        count += node.keys.size();

        if (!node.leaf) {
            for (const auto &child : node.children) {
                countEntries(*child, count);
            }
        }
    }
};

#endif
