#ifndef SJTU_PRIORITY_QUEUE_HPP
#define SJTU_PRIORITY_QUEUE_HPP

#include <cstddef>
#include <functional>
#include "exceptions.hpp"

namespace sjtu {

template<typename T, class Compare = std::less<T>>
class priority_queue {
    struct Node {
        T value;
        Node *left, *right;
        int npl;
        Node(const T& v, Node* l = nullptr, Node* r = nullptr)
            : value(v), left(l), right(r), npl(0) {}
    };

    Node* root_;
    size_t size_;

    static int npl(Node* t) { return t ? t->npl : -1; }

    static Node* merge_(Node* a, Node* b, Compare cmp) {
        if (!a) return b;
        if (!b) return a;
        if (cmp(a->value, b->value)) {
            std::swap(a, b);
        }
        // a is root
        a->right = merge_(a->right, b, cmp);
        if (npl(a->left) < npl(a->right)) {
            std::swap(a->left, a->right);
        }
        a->npl = 1 + npl(a->right);
        return a;
    }

    static Node* copy_(Node* t) {
        if (!t) return nullptr;
        Node* r = new Node(t->value, copy_(t->left), copy_(t->right));
        r->npl = t->npl;
        return r;
    }

    static void clear_(Node* t) {
        if (!t) return;
        clear_(t->left);
        clear_(t->right);
        delete t;
    }

    void swap_with(priority_queue& other) noexcept {
        using std::swap;
        swap(root_, other.root_);
        swap(size_, other.size_);
    }

public:
    priority_queue() : root_(nullptr), size_(0) {}

    priority_queue(const priority_queue &other) : root_(copy_(other.root_)), size_(other.size_) {}

    ~priority_queue() { clear_(root_); }

    priority_queue &operator=(const priority_queue &other) {
        if (this != &other) {
            priority_queue tmp(other);
            swap_with(tmp);
        }
        return *this;
    }

    const T & top() const {
        if (empty()) throw container_is_empty();
        return root_->value;
    }

    void push(const T &e) {
        Node* n = new Node(e);
        try {
            root_ = merge_(root_, n, Compare());
            ++size_;
        } catch (...) {
            delete n;
            throw;
        }
    }

    void pop() {
        if (empty()) throw container_is_empty();
        Node* old = root_;
        try {
            root_ = merge_(root_->left, root_->right, Compare());
        } catch (...) {
            throw;
        }
        delete old;
        --size_;
    }

    size_t size() const { return size_; }

    bool empty() const { return size_ == 0; }

    void merge(priority_queue &other) {
        if (this == &other) return;
        // Need to restore both on exception
        Node* r1 = root_;
        Node* r2 = other.root_;
        size_t s1 = size_;
        size_t s2 = other.size_;
        try {
            root_ = merge_(root_, other.root_, Compare());
            size_ += other.size_;
            other.root_ = nullptr;
            other.size_ = 0;
        } catch (...) {
            root_ = r1;
            other.root_ = r2;
            size_ = s1;
            other.size_ = s2;
            throw;
        }
    }
};

}

#endif
