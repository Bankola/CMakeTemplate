// Copyright 2026 Ivan Trushkov

#ifndef LIB_DOUBLE_LINKED_LIST_DLLIST_H_
#define LIB_DOUBLE_LINKED_LIST_DLLIST_H_

#include <cstddef>
#include <iostream>

template <typename T>
struct Node {
  T _data;
  Node* _next;
  Node* _prev;
  explicit Node(const T& value)
      : _data(value), _next(nullptr), _prev(nullptr) {}
  explicit Node(T&& value)
      : _data(static_cast<T&&>(value)), _next(nullptr), _prev(nullptr) {}
};

template <typename T>
class DLinkedList {
 private:
  Node<T>* _head;
  Node<T>* _tail;
  size_t _size;

 public:
  class Iterator {
   private:
    Node<T>* _node;
    Node<T>* _tail;  // без этого были бы ошибки в данном случае //it =
                     // list.end(); -> --it;

   public:
    explicit Iterator(Node<T>* node = nullptr, Node<T>* tail = nullptr)
        : _node(node), _tail(tail) {}

    T& operator*() { return _node->_data; }

    Iterator& operator=(const Iterator& other) {
      _node = other._node;
      _tail = other._tail;
      return *this;
    }

    bool operator==(const Iterator& other) const {
      return _node == other._node;
    }
    bool operator!=(const Iterator& other) const {
      return _node != other._node;
    }

    Iterator& operator++() {
      if (_node) _node = _node->_next;
      return *this;
    }

    Iterator operator++(int) {
      Iterator tmp = *this;
      ++(*this);
      return tmp;
    }

    Iterator& operator--() {
      if (_node == nullptr) {
        _node = _tail;
      } else if (_node->_prev) {
        _node = _node->_prev;
      }
      return *this;
    }

    Iterator operator--(int) {
      Iterator tmp = *this;
      --(*this);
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

    Iterator& operator-=(size_t n) {
      while (n > 0) {
        Iterator before = *this;
        --(*this);
        if (*this == before) break;
        --n;
      }
      return *this;
    }

    Iterator operator-(size_t n) const {
      Iterator tmp = *this;
      tmp -= n;
      return tmp;
    }
  };

  DLinkedList();
  DLinkedList(const DLinkedList& other);
  DLinkedList& operator=(const DLinkedList& other);
  ~DLinkedList();

  void push_front(const T& val);
  void push_front(T&& val);
  void push_back(const T& val);
  void push_back(T&& val);
  void pop_front();
  void pop_back();
  void clear();
  void print() const;

  Iterator begin() { return Iterator(_head, _tail); }
  Iterator end() { return Iterator(nullptr, _tail); }

  inline bool empty() const noexcept { return _size == 0; }
  inline size_t get_size() const noexcept { return _size; }
  inline Node<T>* get_head() const noexcept { return _head; }
  inline Node<T>* get_tail() const noexcept { return _tail; }
};
#endif  // LIB_DOUBLE_LINKED_LIST_DLLIST_H_
