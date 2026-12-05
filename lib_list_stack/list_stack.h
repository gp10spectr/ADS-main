// Copyright 2026 Khaferl Pavel

#ifndef LIB_LIST_STACK_LIST_STACK_H_
#define LIB_LIST_STACK_LIST_STACK_H_

#include <cstddef>
#include <stdexcept>
#include "lib_list/list.h"

template <typename T>
class TStackList {
 private:
  List<T> data;
  size_t count;

 public:
  explicit TStackList(size_t s = 0);
  TStackList(const TStackList&) = default;
  ~TStackList() = default;

  size_t get_size() const noexcept;
  size_t get_count() const noexcept;
  T& top();
  const T& top() const;
  void push(const T& value);
  T pop();
  bool is_empty() const noexcept;
  bool is_full() const noexcept;
};

template <typename T>
TStackList<T>::TStackList(size_t s) : count(s) {}

template <typename T>
size_t TStackList<T>::get_size() const noexcept {
  return data.get_size();
}

template <typename T>
size_t TStackList<T>::get_count() const noexcept {
  return count;
}

template <typename T>
T& TStackList<T>::top() {
  if (data.is_empty()) {
    throw std::logic_error("stack is empty");
  }
  return *data.begin();
}

template <typename T>
const T& TStackList<T>::top() const {
  if (data.is_empty()) {
    throw std::logic_error("stack is empty");
  }
  return *data.begin();
}

template <typename T>
void TStackList<T>::push(const T& value) {
  if (is_full()) {
    throw std::logic_error("stack is full");
  }
  data.push_front(value);
}

template <typename T>
T TStackList<T>::pop() {
  if (data.is_empty()) {
    throw std::logic_error("stack is empty");
  }
  return data.pop_front();
}

template <typename T>
bool TStackList<T>::is_empty() const noexcept {
  return data.is_empty();
}

template <typename T>
bool TStackList<T>::is_full() const noexcept {
  return count != 0 && data.get_size() >= count;
}

#endif  // LIB_LIST_STACK_LIST_STACK_H_