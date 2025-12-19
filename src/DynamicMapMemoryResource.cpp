#include "DynamicMapMemoryResource.hpp"
#include <iostream>
#include <cstdlib>
#include <new>

// Проверяем компилятор и платформу
#if defined(_MSC_VER) || defined(__MINGW32__) || defined(__MINGW64__)
    // Для MSVC и MinGW на Windows используем _aligned_malloc
    #include <malloc.h>
    #define ALIGNED_ALLOC(size, alignment) _aligned_malloc(size, alignment)
    #define ALIGNED_FREE(ptr) _aligned_free(ptr)
#else
    // Для GCC/Clang на Linux/macOS используем aligned_alloc
    #include <cstdlib>
    #define ALIGNED_ALLOC(size, alignment) aligned_alloc(alignment, size)
    #define ALIGNED_FREE(ptr) free(ptr)
#endif

DynamicMapMemoryResource::~DynamicMapMemoryResource() {
    std::cout << "[MemoryResource] Destructor called. Cleaning up...\n";
    
    for (auto& [ptr, size] : allocated_blocks_) {
        std::cout << "[MemoryResource] Cleaning up " << size 
                  << " bytes at " << ptr << "\n";
        ALIGNED_FREE(ptr);
    }
    allocated_blocks_.clear();
    std::cout << "[MemoryResource] All memory cleaned up\n";
}

void* DynamicMapMemoryResource::do_allocate(std::size_t bytes, std::size_t alignment) {
    void* ptr = ALIGNED_ALLOC(bytes, alignment);
    if (!ptr) {
        throw std::bad_alloc();
    }
    
    allocated_blocks_[ptr] = bytes;
    std::cout << "[MemoryResource] Allocated " << bytes 
              << " bytes at " << ptr << " (alignment: " << alignment << ")\n";
    return ptr;
}

void DynamicMapMemoryResource::do_deallocate(void* p, std::size_t bytes, std::size_t alignment) {
    (void)bytes;
    (void)alignment;
    
    auto it = allocated_blocks_.find(p);
    if (it != allocated_blocks_.end()) {
        std::cout << "[MemoryResource] Deallocated " << it->second 
                  << " bytes at " << p << "\n";
        ALIGNED_FREE(p);
        allocated_blocks_.erase(it);
    } else {
        std::cerr << "[MemoryResource] Error: Trying to deallocate non-allocated pointer!\n";
    }
}

bool DynamicMapMemoryResource::do_is_equal(const std::pmr::memory_resource& other) const noexcept {
    return this == &other;
}

std::size_t DynamicMapMemoryResource::get_allocated_blocks_count() const {
    return allocated_blocks_.size();
}

std::size_t DynamicMapMemoryResource::get_total_allocated_bytes() const {
    std::size_t total = 0;
    for (const auto& [ptr, size] : allocated_blocks_) {
        total += size;
    }
    return total;
}

void DynamicMapMemoryResource::print_statistics() const {
    std::cout << "[MemoryResource] Statistics:\n";
    std::cout << "  Allocated blocks: " << get_allocated_blocks_count() << "\n";
    std::cout << "  Total bytes: " << get_total_allocated_bytes() << "\n";
}
