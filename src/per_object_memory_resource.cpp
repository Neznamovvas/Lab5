#include "../include/per_object_memory_resource.h"
#include <iostream>

per_object_memory_resource::per_object_memory_resource() 
    : allocated_blocks_()
    , free_blocks_() {
}

per_object_memory_resource::~per_object_memory_resource() {
    for (const auto& block : allocated_blocks_) {
        ::operator delete(block.second.original_ptr, block.second.original_size);
    }
    allocated_blocks_.clear();
    
    for (const auto& block : free_blocks_) {
        ::operator delete(block.first.original_ptr, block.first.original_size);
    }
    free_blocks_.clear();
}

void* per_object_memory_resource::do_allocate(size_t bytes, size_t alignment) {
    for (auto it = free_blocks_.begin(); it != free_blocks_.end(); ++it) {
        if (it->first.original_size >= bytes) {
            void* ptr = it->first.original_ptr;
            size_t size = it->first.original_size;
            
            free_blocks_.erase(it);
            void* result = static_cast<char*>(ptr);
            allocated_blocks_[result] = BlockInfo(ptr, size);
            return result;
        }
    }

    void* ptr = ::operator new(bytes);
    allocated_blocks_[ptr] = BlockInfo(ptr, bytes);
    return ptr;
}

void per_object_memory_resource::do_deallocate(void* ptr, size_t bytes, size_t alignment) {
    auto it = allocated_blocks_.find(ptr);
    if (it != allocated_blocks_.end()) {
        void* original_ptr = it->second.original_ptr;
        size_t original_size = it->second.original_size;
        
        allocated_blocks_.erase(it);
        free_blocks_[BlockInfo(original_ptr, original_size)] = true;
    }
}

bool per_object_memory_resource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}