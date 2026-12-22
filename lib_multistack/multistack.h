// Copyright 2026 Ivan Trushkov

#ifndef LIB_MULTISTACK_MULTISTACK_H_
#define LIB_MULTISTACK_MULTISTACK_H_

#include <cstddef>
#include <stdexcept>

template <class T>
class MultiStack {
  std::size_t _n;
  std::size_t _size;
  std::size_t _total;
  T* _data;
  std::size_t* _starts;
  std::size_t* _caps;
  std::size_t* _counts;

  static std::size_t check_count(std::size_t stacks_count);
  void check_index(std::size_t index) const;
  void repack(std::size_t needy);

 public:
  MultiStack(std::size_t stacks_count, std::size_t total_size);
  MultiStack(const MultiStack& other);
  MultiStack& operator=(const MultiStack& other);
  ~MultiStack();

  std::size_t stacks_count() const noexcept;
  std::size_t total_size() const noexcept;
  std::size_t size(std::size_t index) const;

  bool is_empty(std::size_t index) const;
  bool is_full() const noexcept;

  void push(std::size_t index, const T& val);
  T pop(std::size_t index);
  T& top(std::size_t index);
  const T& top(std::size_t index) const;
};
#endif  // LIB_MULTISTACK_MULTISTACK_H_
