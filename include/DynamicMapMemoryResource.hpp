#ifndef DYNAMICMAPMEMORYRESOURCE_HPP
#define DYNAMICMAPMEMORYRESOURCE_HPP

#include <memory_resource>
#include <map>
#include <cstddef>
#include <iostream>

class DynamicMapMemoryResource : public std::pmr::memory_resource {
private:
    std::map<void*, std::size_t> allocated_blocks_;
    
    void* do_allocate(std::size_t bytes, std::size_t alignment) override;
    void do_deallocate(void* p, std::size_t bytes, std::size_t alignment) override;
    bool do_is_equal(const std::pmr::memory_resource& other) const noexcept override;
    
public:
    DynamicMapMemoryResource() {
        std::cout << "[MemoryResource] Created DynamicMapMemoryResource\n";
    }
    
    ~DynamicMapMemoryResource();
    
    DynamicMapMemoryResource(const DynamicMapMemoryResource&) = delete;
    DynamicMapMemoryResource& operator=(const DynamicMapMemoryResource&) = delete;
    
    std::size_t get_allocated_blocks_count() const;
    std::size_t get_total_allocated_bytes() const;
    void print_statistics() const;
};

#endif
