#include "xorlinkedlist.hpp"
#include <iostream>

int main() {
    XORLinkedList<int> list;

    // Push elements
    list.push_back(10);
    list.push_back(20);
    list.push_front(5);
    list.push_back(30);

    std::cout << "List after push_front/push_back: " << &list << "\n";

    // Front and back
    std::cout << "Front: " << list.front() << "\n";
    std::cout << "Back: " << list.back() << "\n";

    // Insert in the middle
    list.insert(15, 2);
    std::cout << "After insert(15, pos=2): " << &list << "\n";

    // Erase element at position
    list.erase(1);
    std::cout << "After erase(pos=1): " << &list << "\n";

    // Pop elements
    list.pop_front();
    std::cout << "After pop_front: " << &list << "\n";

    list.pop_back();
    std::cout << "After pop_back: " << &list << "\n";

    // Iterate manually
    std::cout << "Iterating list with iterators: ";
    for (auto it = list.begin(); it != list.end(); ++it) {
        std::cout << *it << " ";
    }
    std::cout << "\n";

    // Clean up
    list.clean();
    std::cout << "After clean(): size=" << list.getSize() 
              << ", empty=" << std::boolalpha << list.empty() << "\n";

    return 0;
}
