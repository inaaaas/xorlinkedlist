#include "xorlinkedlist.hpp"

template <typename T>
XORLinkedList<T>::Node::Node() : m_val{0}, both{nullptr} {}

template <typename T>
XORLinkedList<T>::Node::Node(T val) : m_val{val}, both{nullptr} {}

template <typename T>
XORLinkedList<T>::XORLinkedList() : head{nullptr}, tail{nullptr}, size{0} {}

//copy ctor
template <typename T>
XORLinkedList<T>::XORLinkedList(const XORLinkedList& other) : head{nullptr}, tail{nullptr}, size{0} {
    Node* prev = nullptr;
    Node* curr = other.head;
    while (curr) {
        push_back(curr->val);
        Node* next = XOR(curr->both, prev);
        prev = curr;
        curr = next;
    }
}
//copy assignment 
template <typename T>
XORLinkedList<T>& XORLinkedList<T>::operator=(const XORLinkedList& other) {
    if (this != &other) {
        clean();
        Node* prev = nullptr;
        Node* curr = other.head;
        while (curr) {
            push_back(curr->val);
            Node* next = XOR(curr->both, prev);
            prev = curr;
            curr = next;
        }
    }
    return *this;
}

//move ctor
template <typename T>
XORLinkedList<T>::XORLinkedList(XORLinkedList&& other) noexcept : head(other.head), tail(other.tail),  size(other.size) {
    other.head = other.tail = nullptr;
    other.size = 0;
}
//move assignment
template <typename T>
XORLinkedList<T>& XORLinkedList<T>::operator=(XORLinkedList&& other) noexcept {
    if (this != &other) {
        clean();
        size = other.size;
        head = other.head;
        tail = other.head;
        other.size = 0;
        other.head = other.tail = nullptr;
    }
    return *this;
}


template <typename T>
void XORLinkedList<T>::push_back(T val) {
    Node* node = new Node(val);
    if (head == nullptr) {
        head = node;
        tail = node;
    }
    else {
        node->both = XOR(tail, nullptr);
        tail->both  = XOR(tail->both, node);
        tail = node;
    }

    ++size;
}


template <typename T>
void XORLinkedList<T>::push_front(T val) {
    Node* node = new Node(val);
    if (head == nullptr) {
        head = node;
        tail = node;
    }
    else {
        node->both = XOR(nullptr, head);
        head->both = XOR(node, head->both);
        head = node;
    }
    ++size;
}
 
template <typename T>
void XORLinkedList<T>::clean() {
    Node* prev = nullptr;
    while (head) {
        Node* next = XOR(head->both, prev);
        prev = head;
        delete head;
        head = next;
    }
    head = nullptr;
    tail = nullptr;
    size = 0;
}

template <typename T>
XORLinkedList<T>::Node* XORLinkedList<T>::XOR(Node* x, Node* y) {
    return reinterpret_cast<Node*>(reinterpret_cast<uintptr_t>(x) ^ reinterpret_cast<uintptr_t>(y));
}

template <typename T>
void XORLinkedList<T>::pop_back() {
    if (head == nullptr) {
        throw std::out_of_range("list is empty");
    }

    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
    }
    else {
        Node* prev = XOR(tail->both, nullptr);
        prev->both = XOR(XOR(prev->both, tail), nullptr);
        delete tail;
        tail = prev;
    }
    --size;
}

template <typename T>
void XORLinkedList<T>::pop_front() {
    if (head == nullptr) {
        throw std::out_of_range("list is empty");
    }

    if (head == tail) {
        delete head;
        head = nullptr;
        tail = nullptr;
    }
    else {
        Node* next = XOR(head->both, nullptr);
        next->both = XOR(XOR(next->both, head), nullptr);
        delete head;
        head = next;
    }
    --size;
}


template <typename T>
void XORLinkedList<T>::insert(T val, int pos) {
    if (pos < 0 || pos > size) {
        throw std::out_of_range("invalid position for insertion");
    }

    Node* prev = XOR(head->both, nullptr);
    Node* curr =  head;
     
    while (pos--) {
        Node* next = XOR(prev, curr->both);
        prev = curr;
        curr = next;
    }

    Node* node = new Node(val);

    node->both = XOR(curr, prev);

    prev->both = XOR(XOR(prev->both, curr), node);
    curr->both = XOR(XOR(curr->both, prev), node);


    ++size;
}

template <typename T>
void XORLinkedList<T>::erase(int pos) {
    if (pos < 0 || pos > size) {
        throw std::out_of_range("invalid position for erase");
    }

    if (pos == 0) {
        pop_front();
        return;
    }

    if (pos == size - 1) {
        pop_back();
        return;
    }

    Node* prev = head->both;
    Node* curr = head;
    Node* next = nullptr;
    while (pos--) {
        next = XOR(prev, curr->both);
        prev = curr;
        curr = next;
    }

    prev->both = XOR(XOR(prev->both, curr), next);
    next->both = XOR(XOR(curr, next->both), prev);

    delete curr;
    --size;
}

template <typename T>
bool XORLinkedList<T>::empty() const {
    // if (size == 0) return true;
    // return false;
    return size == 0;
}

template <typename T>
std::size_t XORLinkedList<T>::getSize() const {
    return size;
}

template <typename T>
T XORLinkedList<T>::front() const {
    if (size == 0) {
        throw std::out_of_range("list is empty");
    }
    return head->val;
}

template <typename T>
T XORLinkedList<T>::back() const {
    if (size == 0) {
        throw std::out_of_range("list is empty");
    }
    return tail->val;
}

template <typename T>
XORLinkedList<T>::~XORLinkedList() {
    clean();
}

template <typename T>
XORLinkedList<T>::Iterator::Iterator(Node* curr, Node* m_prev) : node(curr), prev(m_prev) {}

template <typename T>
XORLinkedList<T>::Iterator::reference XORLinkedList<T>::Iterator::operator*() const{
    return node->val;
}

template <typename T>
XORLinkedList<T>::Iterator::pointer XORLinkedList<T>::Iterator::operator->() const{
    return &(node->val);
}

template <typename T>
XORLinkedList<T>::Iterator& XORLinkedList<T>::Iterator::operator++() {
    Node* next = XOR(node->both, prev);
    prev = node;
    node = next;
    return *this;
}


template  <typename T> 
XORLinkedList<T>::Iterator XORLinkedList<T>::Iterator::operator++(int) {
    Iterator tmp = *this;
    ++(*this);
    return tmp;

}

template <typename T>
XORLinkedList<T>::Iterator& XORLinkedList<T>::Iterator::operator--() {
    Node* prevprev = XOR(prev->both, node);
    node = prev;
    prev = prevprev;
    retrn *this;
}  

template <typename T>
XORLinkedList<T>::Iterator XORLinkedList<T>::Iterator::operator--(int) {
    Iterator tmp = *this;
    --(*this);
    return tmp;
}

template <typename T>
bool XORLinkedList<T>::Iterator::operator==(const Iterator& other) const{
    return node == other.node;
}

template <typename T>
bool XORLinkedList<T>::Iterator::operator!=(const Iterator& other) const {
    return !(*this == other);
}

template <typename T>
std::ostream& operator<<(std::ostream& os, const XORLinkedList<T>* list) {
    Node* prev = nullptr;
    Node* curr = head;
    while (curr) {
        os << curr->val << " ";
        Node* next = XOR(curr->both, prev);
        prev = curr;
        curr = next;
    }
    return os;
}

template <typename T>
typename XORLinkedList<T>::Iterator XORLinkedList<T>::begin() {
    return Iterator{head, nullptr};
}

template <typename T>
typename XORLinkedList<T>::Iterator XORLinkedList<T>::end() {
    return Iterator{nullptr, tail};
}