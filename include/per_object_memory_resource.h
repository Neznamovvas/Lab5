#ifndef _PER_OBJECT_MEMORY_RESOURCE_HPP_
#define _PER_OBJECT_MEMORY_RESOURCE_HPP_

#include <memory_resource>
#include <map>
#include <memory>

class per_object_memory_resource : public std::pmr::memory_resource {
private:
    struct BlockInfo {
        void* original_ptr;
        size_t original_size;
        
        BlockInfo() : original_ptr(nullptr), original_size(0) {}
        BlockInfo(void* ptr, size_t size) : original_ptr(ptr), original_size(size) {}
    };
    
    struct BlockCompare {
        bool operator()(const BlockInfo& a, const BlockInfo& b) const {
            if (a.original_ptr == b.original_ptr) 
                return a.original_size < b.original_size;
            return a.original_ptr < b.original_ptr;
        }
    };

    std::map<void*, BlockInfo> allocated_blocks_;
    std::map<BlockInfo, bool, BlockCompare> free_blocks_;

public:
    per_object_memory_resource();
    virtual ~per_object_memory_resource() override;
    per_object_memory_resource(const per_object_memory_resource&) = delete;
    per_object_memory_resource& operator=(const per_object_memory_resource&) = delete;
    per_object_memory_resource(per_object_memory_resource&&) = delete;
    per_object_memory_resource& operator=(per_object_memory_resource&&) = delete;

protected:
    void* do_allocate(size_t bytes, size_t alignment) override;
    void do_deallocate(void* ptr, size_t bytes, size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;

};

#endif 