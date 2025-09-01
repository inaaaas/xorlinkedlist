#ifndef XORLINKEDLIST_HPP
#define XORLINKEDLIST_HPP

#include <iostream>
#include <iterator>
#include <vector>
#include <algorithm>
#include <cstdint>

template <typename T>
class XORLinkedList {
private:
    struct Node {
        T m_val;
        Node* both;
    public: 
        Node();
        Node(T val);
    };

    Node* head;
    Node* tail;
    std::size_t size;
    

    static Node* XOR(Node* x, Node* y);
public:
    XORLinkedList();
    XORLinkedList(const XORLinkedList& other);
    XORLinkedList& operator=(const XORLinkedList& other);

    XORLinkedList(XORLinkedList&& other) noexcept;
    XORLinkedList& operator=(XORLinkedList&& other) noexcept;

    friend std::ostream& operator<<(std::ostream& os, const XORLinkedList* list);

    void push_back(T val);
    void push_front(T val);

    void clean();

    void pop_back();
    void pop_front();

    void insert(T val, int pos);
    void erase(int pos);

    bool empty() const;
    std::size_t getSize() const;

    T front() const;
    T back() const;

    

    ~XORLinkedList();

private:

    class Iterator {
    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

    private:
        Node* node{};
        Node* m_prev{};

    public:
        Iterator(Node* curr, Node* m_prev);
        reference operator*() const;
        pointer operator->() const;

        Iterator& operator++();
        Iterator operator++(int);

        Iterator& operator--();
        Iterator operator--(int);

        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;

    };

public:
    Iterator begin();
    Iterator end();
    
};


#endif