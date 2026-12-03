// TreeMap.tpp -- implementation of TreeMap<K, V>. Included at the end of TreeMap.h.
//
// Name:
// SDSU ID:
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation. Most of these are easiest to
// write with recursive private helpers that you declare in TreeMap.h.

#include <optional>
#include <stdexcept>
#include <vector>

template <std::totally_ordered K, class V>
TreeMap<K, V>::~TreeMap() {
    // TODO
    destroy(root_);
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::put(const K& key, const V& value) {
    // TODO
    bool inserted = false;
    root_ = insert(root_, key, value, inserted);
    root_ -> color = Color::Black;

    if (inserted)
    {
        ++size_;
    }
    return inserted;
#if 0
    (void)key; (void)value;
    return false;
#endif
}

template <std::totally_ordered K, class V>
std::optional<V> TreeMap<K, V>::get(const K& key) const {
    // TODO
    const Node* node = findNode(root_, key);

    if (node == nullptr)
    {
        return std::nullopt;
    }

    return node -> value;
#if 0
    (void)key;
    return std::nullopt;
#endif
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::contains(const K& key) const {
    // TODO
    return findNode(root_, key) != nullptr;

#if 0
    (void)key;
    return false;
#endif
}

template <std::totally_ordered K, class V>
std::size_t TreeMap<K, V>::size() const {
    return size_;
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::empty() const {
    return size_ == 0;
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>::height() const {
    // TODO
    return subtreeHeight(root_);

#if 0
    return -1;
#endif
}

template <std::totally_ordered K, class V>
std::optional<K> TreeMap<K, V>::floorKey(const K& key) const {
    // TODO
    const Node* node = root_;
    const Node* candidate = nullptr;

    while (node != nullptr)
    {
        if (key < node -> key)
        {
            node = node -> left;
        }

        else if (node -> key < key)
        {
            candidate = node;
            node = node -> right;
        }

        else
        {
            return node -> key;
        }
    }

    if (candidate)
    {
        return std::nullopt;
    }

    return candidate -> key;

#if 0
    (void)key;
    return std::nullopt;
#endif
}

template <std::totally_ordered K, class V>
std::vector<K> TreeMap<K, V>::keys() const {
    // TODO
    std::vector<K> result;
    result.reserve(size_);
    appendKeys(root_, result);
    return result;

#if 0
    return {};
#endif
}

template <std::totally_ordered K, class V>
bool TreeMap<K, V>::remove(const K& key) {
    // EXTRA CREDIT. Leave this stub unchanged if you do not attempt it.
    (void)key;
    throw std::logic_error("TreeMap::remove not implemented");
}

// My red black tree
template <std::totally_ordered K, class V>
bool TreeMap<K, V>::isRed(const Node* node)
{
    return node != nullptr && node->color == Color::Red;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::rotateLeft(Node* node)
{
    Node* promoted = node -> right;
    node -> right = promoted->left;
    promoted -> left = node;
    promoted -> color = node->color;
    node -> color = Color::Red;
    return promoted;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::rotateRight(Node* node)
{
    Node* promoted = node -> left;
    node -> left = promoted->right;
    promoted -> right = node;
    promoted -> color = node->color;
    node -> color = Color::Red;
    return promoted;
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::flipColors(Node* node)
{
    // Split a temporary four node and pass its middle key upward.
    node -> color = node -> color == Color::Red ? Color::Black : Color::Red;
    node -> left -> color = node -> left -> color == Color::Red
                           ? Color::Black : Color::Red;
    node -> right -> color = node->right->color == Color::Red
                            ? Color::Black : Color::Red;
}

template <std::totally_ordered K, class V>
typename TreeMap<K, V>::Node* TreeMap<K, V>::insert(Node* node, const K& key, const V& value, bool& inserted)
{
    if (node == nullptr)
    {
        Node* leaf = new Node{key, value, Color::Red, nullptr, nullptr};
        inserted = true;
        return leaf;
    }

    if (key < node->key)
    {
        node -> left = insert(node -> left, key, value, inserted);
    }

    else if (node->key < key)
    {
        node -> right = insert(node -> right, key, value, inserted);
    }
    else
    {
        node -> value = value;
        return node;
    }

    // Replacing a value must leave every link unchanged.
    if (!inserted)
    {
        return node;
    }

    // one repair can expose the next condition.
    if (isRed(node->right) && !isRed(node->left))
    {
        node = rotateLeft(node);
    }
    if (isRed(node->left) && isRed(node->left->left))
    {
        node = rotateRight(node);
    }
    if (isRed(node->left) && isRed(node->right))
    {
        flipColors(node);
    }
    return node;
}

template <std::totally_ordered K, class V>
const typename TreeMap<K, V>::Node* TreeMap<K, V>::findNode(const Node* node, const K& key) {
    while (node != nullptr)
    {
        if (key < node -> key)
        {
            node = node -> left;
        }
        else if (node -> key < key)
        {
            node = node -> right;
        } else
        {
            return node;
        }
    }
    return nullptr;
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::destroy(Node* node)
{
    if (node == nullptr)
    {
        return;
    }
    destroy(node -> left);
    destroy(node -> right);
    delete node;
}

template <std::totally_ordered K, class V>
int TreeMap<K, V>::subtreeHeight(const Node* node)
{
    if (node == nullptr)
    {
        return -1;
    }
    const int leftHeight = subtreeHeight(node->left);
    const int rightHeight = subtreeHeight(node->right);
    return 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
}

template <std::totally_ordered K, class V>
void TreeMap<K, V>::appendKeys(const Node* node, std::vector<K>& result)
{
    if (node == nullptr)
    {
        return;
    }
    appendKeys(node -> left, result);
    result.push_back(node -> key);
    appendKeys(node -> right, result);
}