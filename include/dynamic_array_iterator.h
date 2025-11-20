#ifndef _DYNAMIC_ARRAY_ITERATOR_HPP_
#define _DYNAMIC_ARRAY_ITERATOR_HPP_

#include <memory_resource>
#include <stdexcept>
#include <iterator>

template<typename T>
class dynamic_array_iterator {
private:
    T* ptr_;

public:
    using iterator_category = std::forward_iterator_tag;
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;

    dynamic_array_iterator(T* ptr = nullptr) : ptr_(ptr) {}

    reference operator*() const { return *ptr_; }
    pointer operator->() const { return ptr_; }

    dynamic_array_iterator& operator++() {
        ++ptr_;
        return *this;
    }

    dynamic_array_iterator operator++(int) {
        dynamic_array_iterator temp = *this;
        ++ptr_;
        return temp;
    }

    bool operator==(const dynamic_array_iterator& other) const {
        return ptr_ == other.ptr_;
    }

    bool operator!=(const dynamic_array_iterator& other) const {
        return ptr_ != other.ptr_;
    }
};

#endif