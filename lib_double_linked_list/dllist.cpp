// Copyright 2026 Ivan Trushkov

#include "../lib_double_linked_list/dllist.h"

#include <algorithm>
#include <iostream>
#include <utility>

template <typename T>
DLinkedList<T>::DLinkedList() : _head(nullptr), _tail(nullptr), _size(0) {}

template <typename T>
DLinkedList<T>::DLinkedList(const DLinkedList& other)
    : _head(nullptr), _tail(nullptr), _size(0) {
  for (Node<T>* cur = other._head; cur != nullptr; cur = cur->_next) {
    push_back(cur->_data);
  }
}

template <typename T>
DLinkedList<T>& DLinkedList<T>::operator=(const DLinkedList& other) {
  if (this != &other) {
    clear();
    for (Node<T>* cur = other._head; cur != nullptr; cur = cur->_next) {
      push_back(cur->_data);
    }
  }
  return *this;
}

template <typename T>
DLinkedList<T>::~DLinkedList() {
  clear();
}

template <typename T>
void DLinkedList<T>::clear() {
  while (_head) {
    pop_front();
  }
}

template <typename T>
void DLinkedList<T>::push_front(const T& val) {
  Node<T>* newNode = new Node<T>(val);
  newNode->_prev = nullptr;
  newNode->_next = _head;
  if (_head) {
    _head->_prev = newNode;
  } else {
    _tail = newNode;
  }
  _head = newNode;
  _size++;
}

template <typename T>
void DLinkedList<T>::push_front(T&& val) {
  Node<T>* newNode = new Node<T>(std::move(val));
  newNode->_prev = nullptr;
  newNode->_next = _head;
  if (_head) {
    _head->_prev = newNode;
  } else {
    _tail = newNode;
  }
  _head = newNode;
  _size++;
}

template <typename T>
void DLinkedList<T>::push_back(const T& val) {
  Node<T>* newNode = new Node<T>(val);
  newNode->_prev = _tail;
  if (_tail) {
    _tail->_next = newNode;
  } else {
    _head = newNode;
  }
  _tail = newNode;
  _size++;
}

template <typename T>
void DLinkedList<T>::push_back(T&& val) {
  Node<T>* newNode = new Node<T>(std::move(val));
  newNode->_prev = _tail;
  if (_tail) {
    _tail->_next = newNode;
  } else {
    _head = newNode;
  }
  _tail = newNode;
  _size++;
}

template <typename T>
void DLinkedList<T>::pop_front() {
  if (!_head) {
    return;
  }
  Node<T>* tmp = _head;
  _head = _head->_next;
  if (_head) {
    _head->_prev = nullptr;
  } else {
    _tail = nullptr;
  }
  _size--;
  delete tmp;
}

template <typename T>
void DLinkedList<T>::pop_back() {
  if (!_tail) {
    return;
  }
  Node<T>* tmp = _tail;
  _tail = _tail->_prev;
  if (_tail) {
    _tail->_next = nullptr;
  } else {
    _head = nullptr;
  }
  _size--;
  delete tmp;
}

template <typename T>
void DLinkedList<T>::print() const {
  Node<T>* cur = _head;
  std::cout << "nullptr";
  while (cur != nullptr) {
    std::cout << "<->" << cur->_data;
    cur = cur->_next;
  }
  std::cout << "<->nullptr\n";
}

template class Node<int>;
template class DLinkedList<int>;
