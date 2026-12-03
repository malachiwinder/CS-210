// HashMap.tpp -- implementation of HashMap<V>. Included at the end of HashMap.h.
//
// Name: Malachi Winder
// SDSU ID: 134145125
//
// Every function below is a stub that compiles but does nothing useful.
// Replace each TODO with your implementation.

#include <cstddef>
#include <optional>
#include <stdexcept>
#include <vector>

#include "HashMap.h"

template <class V>
HashMap<V>::HashMap() : HashMap(DEFAULT_BUCKETS) {}

template <class V>
HashMap<V>::HashMap(std::size_t initialBuckets) {
    // TODO
    (void)initialBuckets;

    if (initialBuckets == 0)
    {
        throw std::invalid_argument("HashMap needs at least 1 bucket");
    }
    buckets_.resize(initialBuckets, nullptr);
}

template <class V>
HashMap<V>::~HashMap() {
    // TODO
    for (Node* head : buckets_)
    {
        while (head != nullptr)
        {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }
}

template <class V>
bool HashMap<V>::put(const std::string& key, const V& value) {
    // TODO
    std::size_t index = hashString(key) % buckets_.size();
    for (Node* node = buckets_[index]; node != nullptr; node = node->next)
    {
        if (node -> key == key)
        {
            node -> value = value;
            return false;
        }
    }

    if (size_ >= buckets_.size())
    {
        if (buckets_.size() > buckets_.max_size() / 2)
        {
            throw std::length_error("HashMap can't double its bucket count");
        }

        rehash(buckets_.size() * 2);
        index = hashString(key) % buckets_.size();
    }

    Node* node = new Node(key, value, buckets_[index]);
    buckets_[index] = node;
    ++size_;
    return true;

#if 0
    (void)key; (void)value;
    return false;
#endif

}

template <class V>
std::optional<V> HashMap<V>::get(const std::string& key) const {
    // TODO
    const Node* Node = findNode(key);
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

template <class V>
bool HashMap<V>::contains(const std::string& key) const {
    // TODO
    return findNode(key) != nullptr;

#if 0
    (void)key;
    return false;
#endif
}

template <class V>
bool HashMap<V>::remove(const std::string& key) {
    // TODO
    const std::size_t index = hashString(key) % buckets_.size();

    // link could be a head or previous node's next pointer
    Node** link = &buckets_[index];
    while (*link != nullptr)
    {
        Node* node = *link;
        if (node -> key == key)
        {
            *link = node -> next;
            delete node;
            --size_;
            return true;
        }

        link = &node ->next;
    }
    return false;
#if 0
    (void)key;
    return false;
#endif
}

template <class V>
std::size_t HashMap<V>::size() const {
    return size_;
}

template <class V>
bool HashMap<V>::empty() const {
    return size_ == 0;
}

template <class V>
std::size_t HashMap<V>::bucketCount() const {
    return buckets_.size();
}

template <class V>
double HashMap<V>::loadFactor() const {
    // TODO
    return static_cast<double>(size_) / static_cast<double>(buckets_.size());

#if 0
    return 0.0;
#endif
}

template <class V>
std::size_t HashMap<V>::longestChain() const {
    // TODO
    std::size_t longest = 0;
    for (const Node* head : buckets_)
    {
        std::size_t length = 0;
        for (const Node* node = head; node != nullptr; node = node -> next)
        {
            ++length;
        }

        if (length > longest)
        {
            longest = length;
        }
    }
    return longest;
#if 0
    return 0;
#endif
}

template <class V>
std::size_t HashMap<V>::hashString(const std::string& s) {
    // TODO: design your own hash function. Do not call std::hash.
    // Justify your choice in your report.

    std::size_t hash = 0;
    for (unsigned char byte : s)
    {
        hash = hash * 131 + byte;
    }
    return hash;

#if 0
    (void)s;
    return 0;
#endif
}

template <class V>
void HashMap<V>::rehash(std::size_t newBucketCount) {
    // TODO
    (void)newBucketCount;

    if (newBucketCount == 0)
    {
        throw std::invalid_argument("HashMap needs at least 1 bucket");
    }

    std::vector<Node*> newBuckets(newBucketCount, nullptr);

    for (Node* head : buckets_)
    {
        while (head != nullptr)
        {
            Node* next = head->next;
            const std::size_t index = hashString(head -> key) % newBucketCount;
            head -> next = newBuckets[index];
            newBuckets[index] = head;
            head = next;
        }
    }
    buckets_.swap(newBuckets);
}

template <class V>
const typename HashMap<V>::Node*HashMap<V>::findNode(const std::string& key) const
{
    const std::size_t index = hashString(key) % buckets_.size();
    for (const Node* node = buckets_[index]; node != nullptr; node = node -> next)
    {
        if (node -> key == key)
        {
            return node;
        }
    }

    return nullptr;
}
