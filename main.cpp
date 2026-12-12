#include <cassert>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>

#include "myqueue.hpp"

std::string capture_display(const MyQueue<int>& q) {
    std::ostringstream oss;
    std::streambuf* old_buf = std::cout.rdbuf(oss.rdbuf());
    q.display();
    std::cout.rdbuf(old_buf);
    return oss.str();
}

void test_basic_fifo() {
    MyQueue<int> Q;
    assert(Q.empty());
    assert(!Q.full());
    assert(Q.size() == 0);
    assert(Q.max_size() == 10);

    for (int item : {1, 2, 3, 5, 7}) {
        Q.push(item);
    }
    assert(Q.front() == 1);
    assert(Q.back() == 7);
    assert(Q.size() == 5);

    Q.front() = 11;
    Q.back() = 77;
    assert(Q.front() == 11);
    assert(Q.back() == 77);
    assert(capture_display(Q) == "11 2 3 5 77 \n");

    int expected[] = {11, 2, 3, 5, 77};
    for (int val : expected) {
        assert(Q.front() == val);
        Q.pop();
    }
    assert(Q.empty());
    assert(Q.size() == 0);
}

void test_circular_wrap_and_clear() {
    MyQueue<int> Q(4);
    assert(Q.max_size() == 4);

    Q.push(10);
    Q.push(20);
    Q.push(30);
    Q.pop();
    Q.pop();
    assert(Q.size() == 1);
    assert(Q.front() == 30);

    Q.push(40);
    Q.push(50);
    Q.push(60);
    assert(Q.full());
    assert(Q.size() == 4);
    assert(Q.front() == 30);
    assert(Q.back() == 60);
    assert(capture_display(Q) == "30 40 50 60 \n");

    Q.clear();
    assert(Q.empty());
    assert(!Q.full());
    assert(Q.size() == 0);

    Q.push(99);
    assert(Q.size() == 1);
    assert(Q.front() == 99);
    assert(Q.back() == 99);
}

void test_copy_and_move() {
    MyQueue<int> Q1(4);
    Q1.push(1);
    Q1.push(2);
    Q1.pop();
    Q1.push(3);
    Q1.push(4);
    Q1.push(5);
    assert(Q1.full());

    MyQueue<int> Q2(Q1);
    assert(Q2.size() == 4);
    assert(capture_display(Q2) == "2 3 4 5 \n");
    Q2.front() = 20;
    assert(Q1.front() == 2);

    MyQueue<int> Q3(2);
    Q3 = Q2;
    assert(Q3.max_size() == 4);
    assert(capture_display(Q3) == "20 3 4 5 \n");

    MyQueue<int>& Q3_ref = Q3;
    Q3 = Q3_ref;
    assert(capture_display(Q3) == "20 3 4 5 \n");

    MyQueue<int> Q4(std::move(Q2));
    assert(Q4.size() == 4);
    assert(capture_display(Q4) == "20 3 4 5 \n");
    assert(Q2.empty());
    assert(Q2.size() == 0);
    assert(Q2.max_size() == 0);

    MyQueue<int> Q5(2);
    Q5.push(8);
    Q5 = std::move(Q4);
    assert(Q5.size() == 4);
    assert(capture_display(Q5) == "20 3 4 5 \n");
    assert(Q4.empty());
    assert(Q4.max_size() == 0);
}

void test_strings() {
    MyQueue<std::string> Q(3);
    std::string a = "alfa";
    std::string b = "beta";
    Q.push(a);
    Q.push(std::move(b));
    Q.push(std::string("gamma"));
    assert(Q.full());
    assert(Q.front() == "alfa");
    assert(Q.back() == "gamma");
    Q.pop();
    assert(Q.front() == "beta");
}

int main() {
    test_basic_fifo();
    test_circular_wrap_and_clear();
    test_copy_and_move();
    test_strings();

    MyQueue<int> demo(5);
    demo.push(11);
    demo.push(22);
    demo.push(33);
    std::cout << "Wszystkie testy zakonczone sukcesem!\n";
    demo.display();
    return 0;
}
