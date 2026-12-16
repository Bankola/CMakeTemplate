// Copyright 2026 Ivan Trushkov

#include "../lib_linked_list/llist.h"

#include <iostream>
#include <utility>

template <typename T>
LinkedList<T>::LinkedList() {
  _head = nullptr;
  _size = 0;
}

template <typename T>
void LinkedList<T>::push_front(const T& val) {
  Node<T>* newNode = new Node<T>(val);
  newNode->_next = _head;
  _head = newNode;
  _size++;
}

template <typename T>
void LinkedList<T>::push_front(T&& val) {
  Node<T>* newNode = new Node<T>(std::move(val));
  newNode->_next = _head;
  _head = newNode;
  _size++;
}

template <typename T>
void LinkedList<T>::pop_front() {
  if (!_head) {
    return;
  }
  Node<T>* tmp = _head;
  _head = _head->_next;
  _size--;
  delete tmp;
}

template <typename T>
void LinkedList<T>::print() const {
  Node<T>* cur = _head;
  while (cur != nullptr) {
    std::cout << cur->_data << "->";
    cur = cur->_next;
  }
  std::cout << "nullptr\n";
}

template class Node<int>;
template class LinkedList<int>;
