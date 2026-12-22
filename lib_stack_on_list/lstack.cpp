// Copyright 2026 Ivan Trushkov
#include "../lib_stack_on_list/lstack.h"

#include "../lib_calculator/lexem.h"

template <class T>
bool TStackOnList<T>::is_empty() const noexcept {
  return _list.empty();
}

template <class T>
std::size_t TStackOnList<T>::size() const noexcept {
  return _list.get_size();
}

template <class T>
void TStackOnList<T>::push(const T& val) {
  _list.push_front(val);
}

template <class T>
T TStackOnList<T>::pop() {
  if (is_empty()) {
    throw std::out_of_range{"ERROR: Stack underflow, can't pop"};
  }
  T val = _list.get_head()->_data;
  _list.pop_front();
  return val;
}

template <class T>
T& TStackOnList<T>::top() {
  if (is_empty()) {
    throw std::out_of_range{"ERROR: Stack is empty, no top"};
  }
  return _list.get_head()->_data;
}

template <class T>
void TStackOnList<T>::clear() {
  _list.clear();
}

template class TStackOnList<int>;
template class TStackOnList<double>;
template class TStackOnList<Lexem>;
