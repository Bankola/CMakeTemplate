// Copyright 2026 Ivan Trushkov

#ifndef LIB_LINKED_LIST_LLIST_H_
#define LIB_LINKED_LIST_LLIST_H_

#include <iostream>

template <typename T>
struct Node {
  T _data;
  Node* _next;
  explicit Node(const T& value) : _data(value), _next(nullptr) {}
};

template <typename T>
class LinkedList {
 private:
  Node<T>* _head;
  size_t _size;
 public:
  LinkedList();

  void push_front(const T& val);
  void push_front(T&& val);
  void pop_front();
  void print() const;

  inline size_t get_size() const noexcept { return _size; }
  inline Node<T>* get_head() const noexcept { return _head; }

};
#endif  // LIB_LINKED_LIST_LLIST_H_
