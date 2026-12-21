// Copyright 2026 Ivan Trushkov
#include "../lib_queue_on_list/lqueue.h"

template <class T>
bool TQueueOnList<T>::is_empty() const noexcept {
  return _list.empty();
}

template <class T>
std::size_t TQueueOnList<T>::size() const noexcept {
  return _list.get_size();
}

template <class T>
void TQueueOnList<T>::push(const T& val) {
  _list.push_back(val);
}

template <class T>
T TQueueOnList<T>::pop() {
  if (is_empty()) {
    throw std::out_of_range("ERROR: Queue is empty, can't pop");
  }
  T val = _list.get_head()->_data;
  _list.pop_front();
  return val;
}

template <class T>
T& TQueueOnList<T>::front() {
  if (is_empty()) {
    throw std::out_of_range("ERROR: Queue is empty, can't get front");
  }
  return _list.get_head()->_data;
}

template <class T>
T& TQueueOnList<T>::back() {
  if (is_empty()) {
    throw std::out_of_range("ERROR: Queue is empty, can't get back");
  }
  return _list.get_tail()->_data;
}

template <class T>
void TQueueOnList<T>::clear() {
  _list.clear();
}

template class TQueueOnList<int>;
template class TQueueOnList<double>;
