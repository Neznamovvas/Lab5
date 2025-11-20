#ifndef _DYNAMIC_ARRAY_HPP_
#define _DYNAMIC_ARRAY_HPP_

#include "dynamic_array_iterator.h"
#include "per_object_memory_resource.h"

template<typename T>
class dynamic_array {
private:
    std::pmr::polymorphic_allocator<T> allocator_;  
    T* data_;
    size_t size_;
    size_t capacity_;

public:
    using iterator = dynamic_array_iterator<T>;
    
    explicit dynamic_array(per_object_memory_resource* mr = nullptr) 
        : allocator_(mr), data_(nullptr), size_(0), capacity_(0) {}
    
    dynamic_array(const dynamic_array& other) 
        : allocator_(other.allocator_), data_(nullptr), size_(0), capacity_(0) {
        reserve(other.size_);
        for (size_t i = 0; i < other.size_; ++i) {
            push_back(other.data_[i]);
        }
    }
    
    dynamic_array& operator=(const dynamic_array& other) {
        if (this != &other) {
            clear();
            reserve(other.size_);
            for (size_t i = 0; i < other.size_; ++i) {
                push_back(other.data_[i]);
            }
        }
        return *this;
    }

    ~dynamic_array() {
        clear();
        if (data_) {
            if (allocator_.resource()) {
                allocator_.deallocate(data_, capacity_);
            } else {
                ::operator delete(data_);
            }
        }
    }

    T& operator[](size_t index) {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }
    const T& operator[](size_t index) const {
        if (index >= size_) throw std::out_of_range("Index out of range");
        return data_[index];
    }
    
    
    T& front() { return data_[0]; }
    const T& front() const { return data_[0]; }
    
    T& back() { return data_[size_ - 1]; }
    const T& back() const { return data_[size_ - 1]; }

    size_t size() const { return size_; }
    bool empty() const { return size_ == 0; }
    size_t capacity() const { return capacity_; }

    void push_back(const T& value) {
        if (size_ >= capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        new(&data_[size_]) T(value);
        ++size_;
    }
    
    void push_back(T&& value) {
        if (size_ >= capacity_) {
            reserve(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        new(&data_[size_]) T(std::move(value));
        ++size_;
    }
    
    void pop_back() {
        if (size_ > 0) {
            --size_;
            data_[size_].~T();
        }
    }
    
    void clear() {
        for (size_t i = 0; i < size_; ++i) {
            data_[i].~T();
        }
        size_ = 0;
    }
    
    void reserve(size_t new_capacity) {
        if (new_capacity <= capacity_) return;
        
        T* new_data = static_cast<T*>(
            allocator_.resource() ? allocator_.allocate(new_capacity)
                : ::operator new(new_capacity * sizeof(T))
        );
        
        for (size_t i = 0; i < size_; ++i) {
            new(&new_data[i]) T(std::move(data_[i]));
            data_[i].~T();
        }
        
        if (data_) {
            if (allocator_.resource()) {
                allocator_.deallocate(data_, capacity_);
            } else {
                ::operator delete(data_);
            }
        }
        
        data_ = new_data;
        capacity_ = new_capacity;
    }
    
    iterator begin() { return iterator(data_); }
    iterator end() { return iterator(data_ + size_); }
};

#endif
