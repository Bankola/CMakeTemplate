// Copyright 2026 Ivan Trushkov

#ifndef LIB_QUEUE_ON_LIST_LQUEUE_H_
#define LIB_QUEUE_ON_LIST_LQUEUE_H_

#include <cstddef>
#include <stdexcept>

#include "../lib_linked_list/llist.h"

template <class T>
class TQueueOnList {
 private:
  LinkedList<T> _list;

 public:
  TQueueOnList() = default;

  bool is_empty() const noexcept;
  std::size_t size() const noexcept;
  void push(const T& val);
  T pop();
  T& front();
  T& back();
  void clear();
};
#endif  // LIB_QUEUE_ON_LIST_LQUEUE_H_
