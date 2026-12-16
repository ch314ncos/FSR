#pragma once

#include <iostream>
#include <string.h>


enum Priority {
    LOW,
    NORMAL,
    MEDIUM,
    IMPORTANT,
    HIGH,
    CRITICAL,
    EMERGENCY
};

const char* getKeyAsString(Priority key);

Priority stringToPriority(const char* s);

class str50 {
    char str[50];

public:
    explicit str50(const char* v="");

    // deep copy
    str50(const str50& other);

    // https://en.cppreference.com/cpp/language/operators
    // https://en.cppreference.com/cpp/language/copy_assignment 
    // без copy-and-swap
    str50& operator=(const str50& other);

    const char* getStr() const;
};

class MaxHeap {
    class Node {
        Priority key;
        str50 value;

    public:
        // конструктор с >= 2 арг со значениями по умолчанию
        Node(Priority k=LOW, const char* v="");

        Priority getKey() const;

        str50 getValue() const;
    };

    int cpct, clen; // capacity, current length
    Node *heap; 

    void resizeHeap();

    void swapNodes(int i, int j);

    void siftUp(int idx);

    void siftDown(int idx);
    
public:

    // конструктор преобразования но нет смысла такого + по умолчанию
    explicit MaxHeap(int capacity=0);

    // https://stackoverflow.com/questions/3279543/what-is-the-copy-and-swap-idiom 
    // https://stackoverflow.com/questions/5695548/public-friend-swap-member-function
    friend void swap(MaxHeap& first, MaxHeap& second);

    MaxHeap(const MaxHeap& other);

    MaxHeap& operator=(MaxHeap other);

    MaxHeap(MaxHeap&& other);

    // // конструктор перемещения
    // MaxHeap(MaxHeap&& other);

    // MaxHeap& operator=(MaxHeap&& other);

    void insert(Priority key, const char* value="");

    bool isEmpty() const;


    // https://en.cppreference.com/cpp/utility/pair
    // https://learn.microsoft.com/ru-ru/cpp/standard-library/pair-structure?view=msvc-170 структура класса msvc
    // https://ru.stackoverflow.com/questions/228541/%D0%A7%D1%82%D0%BE-%D1%82%D0%B0%D0%BA%D0%BE%D0%B5-pair-%D0%B8-%D0%B3%D0%B4%D0%B5-%D0%B8%D1%81%D0%BF%D0%BE%D0%BB%D1%8C%D0%B7%D0%BE%D0%B2%D0%B0%D1%82%D1%8C
    // https://gcc.gnu.org/onlinedocs/libstdc++/manual/pairs.html

    std::pair <Priority, str50> extractTop();

    std::pair <Priority, str50> getTop() const;

    int curLen() const;

    ~MaxHeap();
};

void commands(MaxHeap& h);
