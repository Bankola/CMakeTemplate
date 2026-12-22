// Copyright 2026 Ivan Trushkov
#include "../lib_multistack/multistack.h"

#include <algorithm>

template <class T>
std::size_t MultiStack<T>::check_count(std::size_t stacks_count) {
  if (stacks_count == 0) {
    throw std::invalid_argument("ERROR: Stacks count must be positive");
  }
  return stacks_count;
}

template <class T>
MultiStack<T>::MultiStack(std::size_t stacks_count, std::size_t total_size)
    : _n(check_count(stacks_count)),
      _size(total_size),
      _total(0),
      _data(new T[total_size]),
      _starts(new std::size_t[stacks_count]),
      _caps(new std::size_t[stacks_count]),
      _counts(new std::size_t[stacks_count]()) {
  std::size_t start = 0;
  for (std::size_t i = 0; i < _n; ++i) {
    _starts[i] = start;
    _caps[i] = _size / _n + (i < _size % _n);
    start += _caps[i];
  }
}

template <class T>
MultiStack<T>::MultiStack(const MultiStack& other)
    : _n(other._n),
      _size(other._size),
      _total(other._total),
      _data(new T[other._size]),
      _starts(new std::size_t[other._n]),
      _caps(new std::size_t[other._n]),
      _counts(new std::size_t[other._n]) {
  std::copy(other._data, other._data + _size, _data);
  std::copy(other._starts, other._starts + _n, _starts);
  std::copy(other._caps, other._caps + _n, _caps);
  std::copy(other._counts, other._counts + _n, _counts);
}

template <class T>
MultiStack<T>& MultiStack<T>::operator=(const MultiStack& other) {
  if (this == &other) {
    return *this;
  }
  T* new_data = new T[other._size];
  std::size_t* new_starts = new std::size_t[other._n];
  std::size_t* new_caps = new std::size_t[other._n];
  std::size_t* new_counts = new std::size_t[other._n];
  std::copy(other._data, other._data + other._size, new_data);
  std::copy(other._starts, other._starts + other._n, new_starts);
  std::copy(other._caps, other._caps + other._n, new_caps);
  std::copy(other._counts, other._counts + other._n, new_counts);

  delete[] _data;
  delete[] _starts;
  delete[] _caps;
  delete[] _counts;
  _data = new_data;
  _starts = new_starts;
  _caps = new_caps;
  _counts = new_counts;
  _n = other._n;
  _size = other._size;
  _total = other._total;
  return *this;
}

template <class T>
MultiStack<T>::~MultiStack() {
  delete[] _data;
  delete[] _starts;
  delete[] _caps;
  delete[] _counts;
}

template <class T>
void MultiStack<T>::check_index(std::size_t index) const {
  if (index >= _n) {
    throw std::out_of_range("ERROR: Wrong stack index");
  }
}

template <class T>
std::size_t MultiStack<T>::stacks_count() const noexcept {
  return _n;
}

template <class T>
std::size_t MultiStack<T>::total_size() const noexcept {
  return _size;
}

template <class T>
std::size_t MultiStack<T>::size(std::size_t index) const {
  check_index(index);
  return _counts[index];
}

template <class T>
bool MultiStack<T>::is_empty(std::size_t index) const {
  check_index(index);
  return _counts[index] == 0;
}

template <class T>
bool MultiStack<T>::is_full() const noexcept {
  return _total == _size;
}

template <class T>
void MultiStack<T>::repack(std::size_t needy) {
  const std::size_t spare =
      _size - _total - 1;  // типо резерв для нуждающегося стека(про -1)

  std::size_t* buf = new std::size_t[2 * _n];  // просто по приколу решил в один
                                               // массив запихнуть вместо двух
  std::size_t* new_caps = buf;
  std::size_t* new_starts = buf + _n;

  std::size_t given = 0;
  for (std::size_t i = 0; i < _n; ++i) {  // распределение: кому сколько ячеек
    const std::size_t share =
        _total > 0 ? spare * _counts[i] / _total : spare / _n;
    new_caps[i] = _counts[i] + share;
    given += share;
  }
  ++new_caps[needy];  // то самое -1, выделененное ранее для нуждающегося стека

  for (std::size_t i = 0, left = spare - given; left > 0;
       i = (i + 1) % _n, --left) {  // раздача остатка
    ++new_caps[i];
  }

  std::size_t start = 0;
  for (std::size_t i = 0; i < _n;
       ++i) {  // по новым ёмкостям вычисляю новые начала стеков
    new_starts[i] = start;
    start += new_caps[i];
  }

  for (std::size_t i = 0; i < _n;
       ++i) {  // проходка для стеков со сдвигом влево(слева направо иду)
    if (new_starts[i] < _starts[i]) {
      std::copy(_data + _starts[i], _data + _starts[i] + _counts[i],
                _data + new_starts[i]);
    }
  }
  for (std::size_t i = _n;
       i-- > 0;) {  // проходка для стеков со сдвигом вправо(справа налево иду)
    if (new_starts[i] > _starts[i]) {
      std::copy_backward(_data + _starts[i], _data + _starts[i] + _counts[i],
                         _data + new_starts[i] + _counts[i]);
    }
  }
  std::copy(new_starts, new_starts + _n, _starts);
  std::copy(new_caps, new_caps + _n, _caps);
  delete[] buf;
}

template <class T>
void MultiStack<T>::push(std::size_t index, const T& val) {
  check_index(index);
  if (_counts[index] == _caps[index]) {
    if (is_full()) {
      throw std::out_of_range("ERROR: Stack overflow, can't push");
    }
    repack(index);
  }
  _data[_starts[index] + _counts[index]] = val;
  ++_counts[index];
  ++_total;
}

template <class T>
T MultiStack<T>::pop(std::size_t index) {
  check_index(index);
  if (_counts[index] == 0) {
    throw std::out_of_range("ERROR: Stack underflow, can't pop");
  }
  --_counts[index];
  --_total;
  return _data[_starts[index] + _counts[index]];
}

template <class T>
T& MultiStack<T>::top(std::size_t index) {
  check_index(index);
  if (_counts[index] == 0) {
    throw std::out_of_range("ERROR: Stack is empty, no top");
  }
  return _data[_starts[index] + _counts[index] - 1];
}

template <class T>
const T& MultiStack<T>::top(std::size_t index) const {
  check_index(index);
  if (_counts[index] == 0) {
    throw std::out_of_range("ERROR: Stack is empty, no top");
  }
  return _data[_starts[index] + _counts[index] - 1];
}

template class MultiStack<int>;
template class MultiStack<double>;
