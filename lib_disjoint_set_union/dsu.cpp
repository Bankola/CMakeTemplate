// Copyright 2026 Ivan Trushkov
#include "../lib_disjoint_set_union/dsu.h"

DSU::DSU() {
  _size = 9;
  _data = new size_t[_size];
  _rank = new size_t[_size];
  for (size_t i = 0; i < _size; i++) {
    _data[i] = i;
    _rank[i] = 0;
  }
}
DSU::DSU(size_t size) {
  _size = size;
  _rank = new size_t[_size];
  _data = new size_t[_size];
  for (size_t i = 0; i < _size; i++) {
    _data[i] = i;
    _rank[i] = 0;
  }
}

DSU::~DSU() {
  delete[] _rank;
  delete[] _data;
}

size_t DSU::get_size() const noexcept { return _size; }

const size_t* DSU::get_rank() const noexcept { return _rank; }

const size_t* DSU::get_data() const noexcept { return _data; }

void DSU::unions(int num1, int num2) {
  int root1 = find(num1);
  int root2 = find(num2);

  if (root1 == root2) {
    return;
  }
  size_t index1 = static_cast<size_t>(root1 - 1);
  size_t index2 = static_cast<size_t>(root2 - 1);

  if (_rank[index1] < _rank[index2]) {
    _data[index1] = index2;
  } else if (_rank[index1] > _rank[index2]) {
    _data[index2] = index1;
  } else {
    _data[index2] = index1;
    _rank[index1]++;
  }
}

int DSU::find(size_t elem) {
  if (elem == 0 || elem > _size) {
    throw std::logic_error("Out of range!");
  }
  elem--;
  if (_data[elem] == elem) {
    return elem + 1;
  } else {
    size_t tmp = find(_data[elem] + 1) - 1;
    _data[elem] = tmp;
    return tmp + 1;
  }
}
