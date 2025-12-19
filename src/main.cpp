#include <iostream>
#include "DynamicMapMemoryResource.hpp"
#include "Stack.hpp"

// Упрощенная структура
struct Point {
    int x, y;
    
    Point(int x = 0, int y = 0) : x(x), y(y) {
        std::cout << "Point(" << x << ", " << y << ") created\n";
    }
    
    ~Point() {
        std::cout << "Point(" << x << ", " << y << ") destroyed\n";
    }
    
    friend std::ostream& operator<<(std::ostream& os, const Point& p) {
        return os << "(" << p.x << ", " << p.y << ")";
    }
};

void test_memory_resource_basic() {
    std::cout << "\n=== Базовый тест MemoryResource ===\n";
    DynamicMapMemoryResource mr;
    
    void* p1 = mr.allocate(100, 8);
    std::cout << "Выделено: " << mr.get_allocated_blocks_count() << " блоков\n";
    
    void* p2 = mr.allocate(200, 16);
    std::cout << "Выделено: " << mr.get_allocated_blocks_count() << " блоков\n";
    
    mr.deallocate(p1, 100, 8);
    std::cout << "После освобождения: " << mr.get_allocated_blocks_count() << " блоков\n";
    
    mr.deallocate(p2, 200, 16);
    std::cout << "После освобождения: " << mr.get_allocated_blocks_count() << " блоков\n";
}

void test_stack_simple() {
    std::cout << "\n=== Простой тест Stack (int) ===\n";
    Stack<int> stack;
    
    stack.push(1);
    stack.push(2);
    stack.push(3);
    
    std::cout << "Размер: " << stack.size() << "\n";
    std::cout << "Верхний: " << stack.top() << "\n";
    
    std::cout << "Все элементы: ";
    for (auto it = stack.begin(); it != stack.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";
    
    stack.pop();
    std::cout << "После pop, верхний: " << stack.top() << "\n";
}

void test_stack_with_complex_type() {
    std::cout << "\n=== Тест Stack со сложным типом ===\n";
    
    DynamicMapMemoryResource mr;
    Stack<Point> stack(&mr);
    
    // Используем push
    stack.push(Point(1, 2));
    stack.push(Point(3, 4));
    
    // Используем emplace
    stack.emplace(5, 6);
    stack.emplace(7, 8);
    
    std::cout << "Размер стека: " << stack.size() << "\n";
    std::cout << "Верхний элемент: " << stack.top() << "\n";
    
    std::cout << "Итерация по стеку:\n";
    for (const auto& point : stack) {
        std::cout << "  " << point << "\n";
    }
    
    std::cout << "\nОчистка стека...\n";
    while (!stack.empty()) {
        std::cout << "Удаляем: " << stack.top() << "\n";
        stack.pop();
    }
    
    std::cout << "\nСтатистика MemoryResource:\n";
    mr.print_statistics();
}

int main() {
    std::cout << "Лабораторная работа №5\n";
    std::cout << "Стек с пользовательским аллокатором\n\n";
    
    test_memory_resource_basic();
    test_stack_simple();
    test_stack_with_complex_type();
    
    std::cout << "\n=== Все тесты завершены ===\n";
    return 0;
}
