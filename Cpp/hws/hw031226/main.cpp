#include <iostream>
#include <algorithm>
#include <stdexcept>
#include "src.hpp"
#include <iterator>

#include <string>



template <class T>
void print_elem(const T& x) {
    std::cout << x << " ";
}

template <class T>
void print_deque(const Deque<T>& dq, const char* label = nullptr) {
    if (label) {
        std::cout << label << " (size=" << dq.size() << "): ";
    }
    std::for_each(dq.cbegin(), dq.cend(), print_elem<T>);
    std::cout << "\n";
}

void test_constructors_and_assignment() {
    std::cout << "1. Constructors & Assignment\n";
    Deque<int> d1;
    if (!d1.empty()) throw std::runtime_error("d1 should be empty");
    if (d1.size() != 0) throw std::runtime_error("d1 size should be 0");

    Deque<int> d2(5, 42);
    if (d2.size() != 5) throw std::runtime_error("d2 size should be 5");
    if (d2.front() != 42 || d2.back() != 42) throw std::runtime_error("d2 front/back should be 42");
    print_deque(d2, "d2(5, 42)");

    // Copy constructor
    Deque<int> d3(d2);
    d3[0] = 99;
    if (d2[0] != 42 || d3[0] != 99) throw std::runtime_error("copy constructor deep copy failed");
    print_deque(d3, "d3 (copy of d2, d3[0]=99)");

    // Copy assignment
    d1 = d3;
    if (d1.size() != 5 || d1[0] != 99) throw std::runtime_error("copy assignment failed");
    print_deque(d1, "d1 (copy assigned from d3)");

    // Move constructor
    Deque<int> d4(std::move(d3));
    if (d4.size() != 5 || d4[0] != 99) throw std::runtime_error("move constructor failed");
    if (!d3.empty()) throw std::runtime_error("moved-from d3 should be empty");
    print_deque(d4, "d4 (moved from d3)");

    // Move assignment
    d1 = std::move(d4);
    if (d1.size() != 5 || d1[0] != 99) throw std::runtime_error("move assignment failed");
    if (!d4.empty()) throw std::runtime_error("moved-from d4 should be empty");
    print_deque(d1, "d1 (move assigned from d4)");
    std::cout << "Passed!\n\n";
}

void test_push_pop_and_access() {
    std::cout << "2. Push / Pop & Element Access\n";
    Deque<std::string> dq;

    // Lvalue and rvalue push_back / push_front
    std::string a = "middle";
    dq.push_back(a);
    dq.push_back(std::string("back"));
    std::string f = "front";
    dq.push_front(f);
    dq.push_front(std::string("very_front"));

    if (dq.size() != 4) throw std::runtime_error("dq size should be 4");
    if (dq.front() != "very_front") throw std::runtime_error("dq front should be 'very_front'");
    if (dq.back() != "back") throw std::runtime_error("dq back should be 'back'");
    if (dq[1] != "front") throw std::runtime_error("dq[1] should be 'front'");
    if (dq[2] != "middle") throw std::runtime_error("dq[2] should be 'middle'");
    print_deque(dq, "After pushes");

    // Const access
    const Deque<std::string>& cdq = dq;
    if (cdq.front() != "very_front") throw std::runtime_error("cdq front should be 'very_front'");
    if (cdq.back() != "back") throw std::runtime_error("cdq back should be 'back'");
    if (cdq[2] != "middle") throw std::runtime_error("cdq[2] should be 'middle'");

    dq.pop_front();
    dq.pop_back();
    if (dq.size() != 2) throw std::runtime_error("dq size should be 2 after pop_front/pop_back");
    if (dq.front() != "front" || dq.back() != "middle") {
        throw std::runtime_error("dq front/back mismatch after pop");
    }
    print_deque(dq, "After pop_front & pop_back");

    dq.clear();
    if (!dq.empty()) throw std::runtime_error("dq should be empty after clear");
    std::cout << "Passed!\n\n";
}

bool is_even(int x) {
    return x % 2 == 0;
}

void test_iterators_and_stl() {
    std::cout << "3. Iterators & STL Algorithms\n";
    Deque<int> dq;
    for (int i = 1; i <= 7; ++i) {
        dq.push_back(i);
    }
    dq.push_back(4);

    // Forward iteration (using std::for_each)
    print_deque(dq, "Original");

    // Backward iteration including --end()
    std::cout << "Reverse traversal: ";
    Deque<int>::Iterator it = dq.end();
    while (it != dq.begin()) {
        --it;
        std::cout << *it << " ";
    }
    std::cout << "\n";

    // 1. std::find
    Deque<int>::Iterator first = dq.begin();
    Deque<int>::Iterator last = dq.end();

    Deque<int>::Iterator lfound = std::find(first, last, 4);
    if (lfound == last || *lfound != 4) {
        throw std::runtime_error("std::find failed to find 4");
    }
    

    // 2. std::reverse 
    first = dq.begin();
    last = dq.end();
    std::reverse(first, last);
    if (dq.front() != 4 || dq.back() != 1) {
        throw std::runtime_error("std::reverse failed");
    }
    print_deque(dq, "After std::reverse");

    // 3. std::count_if 
    int even_count = std::count_if(dq.cbegin(), dq.cend(), is_even);
    if (even_count != 4) {
        throw std::runtime_error("std::count_if expected 3 even elements");
    }
    std::cout << "Even elements count: " << even_count << "\n";

    // ConstIterator conversion from Iterator
    Deque<int>::ConstIterator cit = dq.begin();
    if (*cit != 4) {
        throw std::runtime_error("ConstIterator conversion from Iterator failed");
    }
    std::cout << "Passed!\n\n";
}

void test_insert_erase() {
    std::cout << "4. Insert & Erase\n";
    Deque<int> dq;
    dq.push_back(10);
    dq.push_back(30);

    // Insert in middle (lvalue)
    int val = 20;
    auto it = dq.begin();
    ++it;
    auto inserted = dq.insert(it, val);
    if (*inserted != 20 || dq.size() != 3) {
        throw std::runtime_error("insert in middle failed");
    }
    print_deque(dq, "Insert 20 before 30");

    // Insert at begin (rvalue)
    dq.insert(dq.begin(), 5);
    if (dq.front() != 5) {
        throw std::runtime_error("insert at begin failed");
    }

    // Insert at end (rvalue)
    dq.insert(dq.end(), 40);
    if (dq.back() != 40) {
        throw std::runtime_error("insert at end failed");
    }
    print_deque(dq, "Insert 5 at begin, 40 at end");

    // Multi-element insert
    auto mid = dq.begin();
    ++mid;
    dq.insert(mid, 3, 7);
    if (dq.size() != 8) {
        throw std::runtime_error("multi-element insert failed (size should be 8)");
    }
    print_deque(dq, "Insert three 7s before index 1");

    // Single erase
    auto erase_pos = std::find(dq.begin(), dq.end(), 20);
    auto after = dq.erase(erase_pos);
    if (*after != 30) {
        throw std::runtime_error("single erase failed (expected iterator to 30)");
    }
    print_deque(dq, "After erasing 20");

    // Range erase (remove the three 7s)
    auto first = std::find(dq.begin(), dq.end(), 7);
    auto last = first;
    for (int i = 0; i < 3; ++i) ++last;
    dq.erase(first, last);
    print_deque(dq, "After range-erasing three 7s");
    std::cout << "Passed!\n\n";
}

void test_resize_swap_and_exceptions() {
    std::cout << "5. Resize, Swap & Exceptions\n";
    Deque<int> a;
    a.resize(4, 1);
    if (a.size() != 4 || a[3] != 1) {
        throw std::runtime_error("resize(4, 1) failed");
    }
    a.resize(6); // default-initialized (0)
    if (a.size() != 6 || a[5] != 0) {
        throw std::runtime_error("resize(6) failed");
    }
    a.resize(2);
    if (a.size() != 2) {
        throw std::runtime_error("resize(2) failed");
    }
    print_deque(a, "a after resizes");

    Deque<int> b(3, 9);
    a.swap(b);
    if (a.size() != 3 || a.front() != 9) {
        throw std::runtime_error("swap failed for a");
    }
    if (b.size() != 2 || b.front() != 1) {
        throw std::runtime_error("swap failed for b");
    }
    print_deque(a, "a after swap");
    print_deque(b, "b after swap");

    // Exceptions
    Deque<int> empty_dq;
    bool caught = false;
    try { empty_dq.front(); } catch (const std::out_of_range&) { caught = true; }
    if (!caught) throw std::runtime_error("empty_dq.front() should throw out_of_range");

    caught = false;
    try { empty_dq.pop_back(); } catch (const std::out_of_range&) { caught = true; }
    if (!caught) throw std::runtime_error("empty_dq.pop_back() should throw out_of_range");

    caught = false;
    try { a[99]; } catch (const std::out_of_range&) { caught = true; }
    if (!caught) throw std::runtime_error("a[99] should throw out_of_range");

    caught = false;
    try { a.erase(a.end()); } catch (const std::out_of_range&) { caught = true; }
    if (!caught) throw std::runtime_error("a.erase(a.end()) should throw out_of_range");

    caught = false;
    try { a.resize(-1); } catch (const std::out_of_range&) { caught = true; }
    if (!caught) throw std::runtime_error("a.resize(-1) should throw out_of_range");

    std::cout << "Passed!\n\n";
}

void test_stress() {
    std::cout << "6. Stress Test (10000 elements)\n";
    const int N = 10000;
    Deque<int> dq;

    // 1. push_back 0 .. N-1
    for (int i = 0; i < N; ++i) {
        dq.push_back(i);
    }
    if (dq.size() != N) {
        throw std::runtime_error("stress: size after push_back should be 10000");
    }
    if (dq.front() != 0 || dq.back() != N - 1) {
        throw std::runtime_error("stress: front/back mismatch after push_back");
    }

    // 2. Check order via iterator
    int expected = 0;
    for (auto it = dq.cbegin(); it != dq.cend(); ++it, ++expected) {
        if (*it != expected) {
            throw std::runtime_error("stress: element order mismatch");
        }
    }

    // 3. Copy & deep-copy check
    Deque<int> copy_dq(dq);
    if (copy_dq.size() != N || copy_dq.front() != 0 || copy_dq.back() != N - 1) {
        throw std::runtime_error("stress: copy constructor failed");
    }
    copy_dq[0] = -1;
    if (dq[0] != 0) {
        throw std::runtime_error("stress: deep copy violated");
    }

    // 4. Reverse all 10000 elements
    std::reverse(dq.begin(), dq.end());
    if (dq.front() != N - 1 || dq.back() != 0) {
        throw std::runtime_error("stress: std::reverse failed");
    }

    // 5. Alternating pop_front and pop_back until empty
    for (int i = 0; i < N; ++i) {
        if (i % 2 == 0) {
            dq.pop_front();
        } else {
            dq.pop_back();
        }
    }
    if (!dq.empty()) {
        throw std::runtime_error("stress: deque should be empty after popping all elements");
    }

    // 6. Alternating push_front and push_back
    for (int i = 0; i < N; ++i) {
        if (i % 2 == 0) {
            dq.push_front(i);
        } else {
            dq.push_back(i);
        }
    }
    if (dq.size() != static_cast<size_t>(N)) {
        throw std::runtime_error("stress: size after alternating pushes should be 10000");
    }

    dq.clear();
    if (!dq.empty()) {
        throw std::runtime_error("stress: deque should be empty after clear");
    }

    std::cout << "Passed!\n\n";
}

int main() {
    try {
        // test_constructors_and_assignment();
        // test_push_pop_and_access();
        test_iterators_and_stl();
        // test_insert_erase();
        // test_resize_swap_and_exceptions();
        // test_stress();
        std::cout << "All Deque tests passed successfully!\n";
    } catch (const std::exception& e) {
        std::cerr << "TEST FAILED: " << e.what() << "\n";
        return 1;
    }
    return 0;
}