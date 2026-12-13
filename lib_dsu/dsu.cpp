#include "lib_dsu/dsu.h"

// [1; N]
// 1 2 3 4 5 6 7 8 9
// 0 1 2 3 4 5 6 7 8
size_t DSU::get_size() const noexcept {
  return size;
}

DSU::DSU(size_t s) {
  size = s;
  parent = new size_t[size];
  for (size_t i = 0; i < s; i++) {
	  parent[i] = i + 1;
  }
  rank = new size_t[size];
  for (size_t i = 0; i < s; i++) {
	  rank[i] = 0;
  }
}

// risky move
DSU::~DSU() noexcept {
  delete[] parent;
  delete[] rank;
  size = 0;
}

// make +1 method for returning rank for exact member???
size_t DSU::find(size_t element) {
  if (element == 0 || element > size)
    throw std::out_of_range("out of size");
  size_t& p = parent[element - 1];
  if (p == element)
    return element;
  p = find(p);
  return p;
}

void DSU::uni(size_t first, size_t second) {
  size_t rf = find(first);
  size_t rs = find(second);
  if (rf == rs)
    return;
  if (rank[rf - 1] < rank[rs - 1])
    std::swap(rf, rs);
  parent[rs - 1] = rf;
  if (rank[rf - 1] == rank[rs - 1])
    rank[rf - 1]++;
}
