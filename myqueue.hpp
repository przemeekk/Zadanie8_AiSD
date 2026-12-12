#ifndef MYQUEUE_HPP
#define MYQUEUE_HPP

#include <iostream>
#include <cassert>
#include <cstddef>
#include <utility>

template <typename T>
class MyQueue {
    T* tab;
    std::size_t msize;
    std::size_t head;
    std::size_t tail;
public:
    MyQueue(std::size_t s=10) : msize(s+1), head(0), tail(0) {
        tab = new T[s+1];
        assert( tab != nullptr );
    }
    ~MyQueue() { delete [] tab; }
    MyQueue(const MyQueue& other);
    MyQueue(MyQueue&& other);
    MyQueue& operator=(const MyQueue& other);
    MyQueue& operator=(MyQueue&& other);
    bool empty() const { return head == tail; }
    bool full() const { return (head + msize -1) % msize == tail; }
    std::size_t size() const { return (tail - head + msize) % msize; }
    std::size_t max_size() const { return msize-1; }
    void push(const T& item);
    void push(T&& item);
    T& front() { return tab[head]; }
    T& back() { return tab[(tail + msize -1) % msize]; }
    void pop();
    void clear();
    void display() const;
};

template <typename T>
MyQueue<T>::MyQueue(const MyQueue& other)
    : msize(other.msize), head(other.head), tail(other.tail) {
    tab = new T[msize];
    assert( tab != nullptr );
    for (std::size_t i = head; i != tail; i = (i + 1) % msize) {
        tab[i] = other.tab[i];
    }
}

template <typename T>
MyQueue<T>::MyQueue(MyQueue&& other)
    : tab(other.tab), msize(other.msize), head(other.head), tail(other.tail) {
    other.tab = nullptr;
    other.msize = 1;
    other.head = 0;
    other.tail = 0;
}

template <typename T>
MyQueue<T>& MyQueue<T>::operator=(const MyQueue& other) {
    if (this != &other) {
        delete [] tab;
        msize = other.msize;
        head = other.head;
        tail = other.tail;
        tab = new T[msize];
        assert( tab != nullptr );
        for (std::size_t i = head; i != tail; i = (i + 1) % msize) {
            tab[i] = other.tab[i];
        }
    }
    return *this;
}

template <typename T>
MyQueue<T>& MyQueue<T>::operator=(MyQueue&& other) {
    if (this != &other) {
        delete [] tab;
        tab = other.tab;
        msize = other.msize;
        head = other.head;
        tail = other.tail;
        other.tab = nullptr;
        other.msize = 1;
        other.head = 0;
        other.tail = 0;
    }
    return *this;
}

template <typename T>
void MyQueue<T>::push(const T& item) {
    assert(!full());
    tab[tail] = item;
    tail = (tail + 1) % msize;
}

template <typename T>
void MyQueue<T>::push(T&& item) {
    assert(!full());
    tab[tail] = std::move(item);
    tail = (tail + 1) % msize;
}

template <typename T>
void MyQueue<T>::pop() {
    assert(!empty());
    head = (head + 1) % msize;
}

template <typename T>
void MyQueue<T>::clear() {
    head = tail = 0;
}

template <typename T>
void MyQueue<T>::display() const {
    for (std::size_t i = head; i != tail; i = (i + 1) % msize) {
        std::cout << tab[i] << " ";
    }
    std::cout << std::endl;
}

#endif
