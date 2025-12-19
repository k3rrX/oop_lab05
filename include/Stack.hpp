#ifndef STACK_HPP
#define STACK_HPP

#include <memory_resource>
#include <iterator>
#include <initializer_list>
#include <stdexcept>
#include <memory>
#include <vector>
#include <algorithm>
#include <utility>

template<typename T>
class Stack {
private:
    struct Node {
        T data;
        Node* next;
        
        // Конструктор для copy/move
        Node(const T& d, Node* n = nullptr) : data(d), next(n) {}
        Node(T&& d, Node* n = nullptr) : data(std::move(d)), next(n) {}
        
        // Конструктор для perfect forwarding
        template<typename... Args>
        Node(Node* n, Args&&... args) : data(std::forward<Args>(args)...), next(n) {}
    };
    
    Node* top_;
    std::size_t size_;
    std::pmr::polymorphic_allocator<Node> allocator_;
    
public:
    class Iterator {
    private:
        Node* current_;
        
    public:
        using iterator_category = std::forward_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;
        
        explicit Iterator(Node* node = nullptr) : current_(node) {}
        
        reference operator*() const { return current_->data; }
        pointer operator->() const { return &current_->data; }
        Iterator& operator++() { current_ = current_->next; return *this; }
        Iterator operator++(int) { Iterator tmp = *this; ++(*this); return tmp; }
        bool operator==(const Iterator& other) const { return current_ == other.current_; }
        bool operator!=(const Iterator& other) const { return !(*this == other); }
    };
    
    explicit Stack(std::pmr::memory_resource* mr = std::pmr::get_default_resource())
        : top_(nullptr), size_(0), allocator_(mr) {}
    
    Stack(std::initializer_list<T> init, std::pmr::memory_resource* mr = std::pmr::get_default_resource())
        : top_(nullptr), size_(0), allocator_(mr) {
        std::vector<T> temp(init.begin(), init.end());
        std::for_each(temp.rbegin(), temp.rend(), [this](const T& value) {
            push(value);
        });
    }
    
    Stack(const Stack& other) : top_(nullptr), size_(0), allocator_(other.allocator_) {
        if (!other.empty()) {
            Stack temp;
            Node* current = other.top_;
            while (current) {
                temp.push(current->data);
                current = current->next;
            }
            current = temp.top_;
            while (current) {
                push(current->data);
                current = current->next;
            }
        }
    }
    
    Stack(Stack&& other) noexcept
        : top_(other.top_), size_(other.size_), allocator_(std::move(other.allocator_)) {
        other.top_ = nullptr;
        other.size_ = 0;
    }
    
    ~Stack() { clear(); }
    
    Stack& operator=(const Stack& other) {
        if (this != &other) {
            clear();
            // Не присваиваем аллокатор, так как operator= удален
            // Вместо этого создаем временный стек
            if (!other.empty()) {
                Stack temp(other);
                top_ = temp.top_;
                size_ = temp.size_;
                temp.top_ = nullptr;
                temp.size_ = 0;
            }
        }
        return *this;
    }
    
    Stack& operator=(Stack&& other) noexcept {
        if (this != &other) {
            clear();
            top_ = other.top_;
            size_ = other.size_;
            allocator_ = std::move(other.allocator_);
            other.top_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }
    
    T& top() {
        if (empty()) throw std::runtime_error("Stack is empty");
        return top_->data;
    }
    
    const T& top() const {
        if (empty()) throw std::runtime_error("Stack is empty");
        return top_->data;
    }
    
    void push(const T& value) {
        Node* new_node = allocator_.allocate(1);
        ::new(static_cast<void*>(new_node)) Node(value, top_);
        top_ = new_node;
        ++size_;
    }
    
    void push(T&& value) {
        Node* new_node = allocator_.allocate(1);
        ::new(static_cast<void*>(new_node)) Node(std::move(value), top_);
        top_ = new_node;
        ++size_;
    }
    
    template<typename... Args>
    void emplace(Args&&... args) {
        Node* new_node = allocator_.allocate(1);
        ::new(static_cast<void*>(new_node)) Node(top_, std::forward<Args>(args)...);
        top_ = new_node;
        ++size_;
    }
    
    void pop() {
        if (!empty()) {
            Node* old_top = top_;
            top_ = top_->next;
            old_top->~Node();
            allocator_.deallocate(old_top, 1);
            --size_;
        }
    }
    
    void clear() {
        while (!empty()) {
            pop();
        }
    }
    
    bool empty() const { return size_ == 0; }
    std::size_t size() const { return size_; }
    
    Iterator begin() { return Iterator(top_); }
    Iterator end() { return Iterator(nullptr); }
    Iterator begin() const { return Iterator(top_); }
    Iterator end() const { return Iterator(nullptr); }
    
    std::pmr::polymorphic_allocator<Node> get_allocator() const { return allocator_; }
};

#endif
