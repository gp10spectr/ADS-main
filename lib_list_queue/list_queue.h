// Copyright 2026 Khaferl Pavel

#ifndef LIB_QUEUE_LIST_QUEUE_LIST_H_
#define LIB_QUEUE_LIST_QUEUE_LIST_H_

#include <cstddef>
#include <stdexcept>
#include "lib_list/list.h"

template <typename T>
class TQueueList {
 private:
  List<T> data;
  size_t count;

 public:
  explicit TQueueList(size_t s = 0);
  TQueueList(const TQueueList&) = default;
  TQueueList(TQueueList&&) noexcept = default;
  ~TQueueList() = default;

  TQueueList& operator=(const TQueueList&) = default;
  TQueueList& operator=(TQueueList&&) noexcept = default;

  size_t get_size() const noexcept;
  size_t get_count() const noexcept;
  T& get_front();
  const T& get_front() const;
  bool is_empty() const noexcept;
  bool is_full() const noexcept;
  void push(const T& value);
  T pop();
};

template <typename T>
TQueueList<T>::TQueueList(size_t s) : count(s) {}

template <typename T>
size_t TQueueList<T>::get_size() const noexcept {
  return data.get_size();
}

template <typename T>
size_t TQueueList<T>::get_count() const noexcept {
  return count;
}

template <typename T>
T& TQueueList<T>::get_front() {
  if (data.is_empty()) {
    throw std::logic_error("empty");
  }
  return *data.begin();
}

template <typename T>
const T& TQueueList<T>::get_front() const {
  if (data.is_empty()) {
    throw std::logic_error("empty");
  }
  return *data.begin();
}

template <typename T>
bool TQueueList<T>::is_empty() const noexcept {
  return data.is_empty();
}

template <typename T>
bool TQueueList<T>::is_full() const noexcept {
  return count != 0 && data.get_size() >= count;
}

template <typename T>
void TQueueList<T>::push(const T& value) {
  if (is_full()) {
    throw std::logic_error("full");
  }
  data.push_back(value);
}

template <typename T>
T TQueueList<T>::pop() {
  if (data.is_empty()) {
    throw std::logic_error("empty");
  }
  return data.pop_front();
}

#endif  // LIB_QUEUE_LIST_QUEUE_LIST_H_