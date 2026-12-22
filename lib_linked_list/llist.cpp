// Copyright 2026 Ivan Trushkov

#include "../lib_linked_list/llist.h"

#include <iostream>
#include <utility>

#include "../lib_calculator/lexem.h"

template <typename T>
LinkedList<T>::LinkedList() : _head(nullptr), _tail(nullptr), _size(0) {}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList& other)
    : _head(nullptr), _tail(nullptr), _size(0) {
  for (Node<T>* cur = other._head; cur != nullptr; cur = cur->_next) {
    push_back(cur->_data);
  }
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList& other) {
  if (this != &other) {
    clear();
    for (Node<T>* cur = other._head; cur != nullptr; cur = cur->_next) {
      push_back(cur->_data);
    }
  }
  return *this;
}

template <typename T>
LinkedList<T>::~LinkedList() {
  clear();
}

template <typename T>
void LinkedList<T>::clear() {
  while (_head) {
    pop_front();
  }
}

template <typename T>
void LinkedList<T>::push_front(const T& val) {
  Node<T>* newNode = new Node<T>(val);
  newNode->_next = _head;
  _head = newNode;
  if (!_tail) {
    _tail = newNode;
  }
  _size++;
}

template <typename T>
void LinkedList<T>::push_front(T&& val) {
  Node<T>* newNode = new Node<T>(std::move(val));
  newNode->_next = _head;
  _head = newNode;
  if (!_tail) {
    _tail = newNode;
  }
  _size++;
}

template <typename T>
void LinkedList<T>::push_back(const T& val) {
  Node<T>* newNode = new Node<T>(val);
  if (_tail) {
    _tail->_next = newNode;
  } else {
    _head = newNode;
  }
  _tail = newNode;
  _size++;
}

template <typename T>
void LinkedList<T>::push_back(T&& val) {
  Node<T>* newNode = new Node<T>(std::move(val));
  if (_tail) {
    _tail->_next = newNode;
  } else {
    _head = newNode;
  }
  _tail = newNode;
  _size++;
}

template <typename T>
void LinkedList<T>::pop_front() {
  if (!_head) {
    return;
  }
  Node<T>* tmp = _head;
  _head = _head->_next;
  if (!_head) {
    _tail = nullptr;
  }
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
template class Node<double>;
template class LinkedList<double>;
template class Node<Lexem>;
template class LinkedList<Lexem>;
