// Copyright 2026 Ivan Trushkov

#ifndef LIB_LINKED_LIST_LLIST_H_
#define LIB_LINKED_LIST_LLIST_H_

#include <cstddef>
#include <iostream>
#include <utility>

template <typename T>
struct Node {
  T _data;
  Node* _next;
  explicit Node(const T& value) : _data(value), _next(nullptr) {}        // copy
  explicit Node(T&& value) : _data(std::move(value)), _next(nullptr) {}  // move
};

template <typename T>
class LinkedList {
 private:
  Node<T>* _head;
  Node<T>* _tail;
  size_t _size;

 public:
  class Iterator {
   private:
    Node<T>* _node;

   public:
    explicit Iterator(Node<T>* node = nullptr) : _node(node) {}

    Iterator(const Iterator& other) = default;

    T& operator*() { return _node->_data; }

    Iterator& operator=(const Iterator& other) {
      _node = other._node;
      return *this;
    }

    bool operator==(const Iterator& other) const {
      return _node == other._node;
    }

    bool operator!=(const Iterator& other) const {
      return _node != other._node;
    }

    Iterator& operator++() {
      if (_node) {
        _node = _node->_next;
      }
      return *this;
    }

    Iterator operator++(int) {
      Iterator tmp = *this;
      ++(*this);
      return tmp;
    }

    Iterator& operator+=(size_t n) {
      while (n > 0 && _node) {
        _node = _node->_next;
        --n;
      }
      return *this;
    }

    Iterator operator+(size_t n) const {
      Iterator tmp = *this;
      tmp += n;
      return tmp;
    }
  };

  LinkedList();
  LinkedList(const LinkedList& other);
  LinkedList& operator=(const LinkedList& other);
  ~LinkedList();

  void push_front(const T& val);
  void push_front(T&& val);
  void push_back(const T& val);
  void push_back(T&& val);
  void pop_front();
  void clear();
  void print() const;

  Iterator begin() { return Iterator(_head); }
  Iterator end() { return Iterator(nullptr); }
  Iterator begin() const { return Iterator(_head); }
  Iterator end() const { return Iterator(nullptr); }

  inline bool empty() const noexcept { return _size == 0; }
  inline size_t get_size() const noexcept { return _size; }
  inline Node<T>* get_head() const noexcept { return _head; }
  inline Node<T>* get_tail() const noexcept { return _tail; }
};
#endif  // LIB_LINKED_LIST_LLIST_H_
