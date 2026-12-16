#include "src.hpp"
#include <iostream>

/*
Особеннтости реализации:
1. если ключ введен некорренктно или вообще не то значение ключа при вставке, то становится LOW

Идеи:
перегрузить cout для кучи
*/



// using директива https://cpp-kt.github.io/cpp-notes/16_namespaces_using_adl.html
using namespace std;

const char* getKeyAsString(Priority key) {
    if (key == EMERGENCY)
        return "EMERGENCY";
    else if (key == CRITICAL)
        return "CRITICAL";
    else if (key == HIGH)
        return "HIGH";
    else if (key == IMPORTANT)
        return "IMPORTANT";
    else if (key == MEDIUM)
        return "MEDIUM";
    else if (key == NORMAL)
        return "NORMAL";
    else
        return "LOW";
}

Priority stringToPriority(const char* s) {
    Priority p;

    if (strcmp(s, "EMERGENCY") == 0 || strcmp(s, "emergency") == 0)
        p = EMERGENCY;
    else if (strcmp(s, "CRITICAL") == 0 || strcmp(s, "critical") == 0)
        p = CRITICAL;
    else if (strcmp(s, "HIGH") == 0 || strcmp(s, "high") == 0)
        p = HIGH;
    else if (strcmp(s, "IMPORTANT") == 0 || strcmp(s, "important") == 0)
        p = IMPORTANT;
    else if (strcmp(s, "MEDIUM") == 0 || strcmp(s, "medium") == 0)
        p = MEDIUM;
    else if (strcmp(s, "NORMAL") == 0 || strcmp(s, "normal") == 0)
        p = NORMAL;
    else
        p = LOW;

    return p;
}


str50::str50(const char* v) {
    if (v == nullptr)
        strcpy(str, "");
    else  {
        strncpy(str, v, 50);
        str[49] = '\0';
    }
}

// deep copy
str50::str50(const str50& other) {
    strcpy(str, other.getStr());
}

// https://en.cppreference.com/cpp/language/operators
// https://en.cppreference.com/cpp/language/copy_assignment 
// без copy-and-swap idiom
str50& str50::operator=(const str50& other) {
    if (this != &other) 
        strcpy(str, other.getStr());

    return *this;
}

const char* str50::getStr() const { 
    return str;
}



// конструктор с >= 2 арг со значениями по умолчанию
MaxHeap::Node::Node(Priority k, const char* v): key(k) {
    value = str50(v); 
}

Priority MaxHeap::Node::getKey() const {
    return key;
}

str50 MaxHeap::Node::getValue() const {
    return value;
}

void MaxHeap::resizeHeap() {
    int new_cpct = cpct * 2;
    if (cpct == 0) 
        new_cpct = 1;
    
    Node* new_heap = new Node[new_cpct];
    for (int i = 0; i < clen; i++) 
        new_heap[i] = heap[i]; // копирование данных
    
    delete[] heap;
    heap = new_heap;
    cpct = new_cpct;
}

void MaxHeap::swapNodes(int i, int j) { // можно написать через ссылки, но смысл
    Node tmp = heap[i];
    heap[i] = heap[j];
    heap[j] = tmp;
}

void MaxHeap::siftUp(int idx) {
    bool f=1;
    while (idx && f) {
        int par = (idx-1)/2;

        // https://stackoverflow.com/questions/5476759/compiler-warning-suggest-parentheses-around-assignment-used-as-truth-value
        if ( (f = (heap[par].getKey() < heap[idx].getKey())) ) {
            swapNodes(idx, par);
            idx = par;
        }
    }
}

void MaxHeap::siftDown(int idx) {
    int f=1;
    // считаем что idx изначально вводится верно то есть < clen, а дальше проверка не нужна так как idx=largest < clen 
    while (f) {     
        int left = 2*idx + 1;
        int right = 2*idx + 2;

        int largest = idx;
        
        if (left < clen && heap[left].getKey() > heap[largest].getKey())
            largest = left;

        if (right < clen && heap[right].getKey() > heap[largest].getKey())
            largest = right;
        
        // https://stackoverflow.com/questions/5476759/compiler-warning-suggest-parentheses-around-assignment-used-as-truth-value
        if ( (f = !(largest == idx)) ) {
            swapNodes(idx, largest);
            idx = largest;
        }
    }
}

// конструктор преобразования но нет смысла такого + по умолчанию
MaxHeap::MaxHeap(int capacity) 
    : cpct(capacity), clen(0)
{
    if (capacity < 0) cpct = 0;
    heap = new Node[cpct];
}

// https://stackoverflow.com/questions/3279543/what-is-the-copy-and-swap-idiom 
// https://stackoverflow.com/questions/5695548/public-friend-swap-member-function
void swap(MaxHeap& first, MaxHeap& second) { 
    MaxHeap::Node* h_tmp = first.heap;
    int clen_tmp = first.clen;
    int cpct_tmp = first.cpct;

    first.heap = second.heap;
    first.clen = second.clen;
    first.cpct = second.cpct;

    second.heap = h_tmp;
    second.clen = clen_tmp;
    second.cpct = cpct_tmp;
}

MaxHeap::MaxHeap(const MaxHeap& other)
    : cpct(other.cpct), clen(other.clen)
{
    heap = new Node[cpct];
    
    for (int i=0; i<clen; i++) {
        heap[i] = other.heap[i];
    }  
}

MaxHeap& MaxHeap::operator=(MaxHeap other) {
    swap(*this, other);
    
    return *this;
}

MaxHeap::MaxHeap(MaxHeap&& other)
    : cpct(0), clen(0), heap(nullptr)
{
    swap(*this, other);
}

// // конструктор перемещения
// MaxHeap::MaxHeap(MaxHeap&& other)
//     : cpct(other.cpct), clen(other.clen), heap(other.heap)
// {
//     other.cpct = 0;
//     other.clen = 0;
//     other.heap = nullptr;
// }

// MaxHeap& MaxHeap::operator=(MaxHeap&& other) {
//     if (this != &other) {
//         cpct = other.cpct; 
//         clen = other.clen; 
//         heap = other.heap;

//         other.cpct = 0;
//         other.clen = 0;
//         other.heap = nullptr;
//     }

//     return *this;
// }

void MaxHeap::insert(Priority key, const char* value) {
    if (clen == cpct) resizeHeap();

    heap[clen] = Node(key, value);
    siftUp(clen);
    clen++;
}

bool MaxHeap::isEmpty() const {
    return clen == 0;
}


// https://en.cppreference.com/cpp/utility/pair
// https://learn.microsoft.com/ru-ru/cpp/standard-library/pair-structure?view=msvc-170 структура класса msvc
// https://ru.stackoverflow.com/questions/228541/%D0%A7%D1%82%D0%BE-%D1%82%D0%B0%D0%BA%D0%BE%D0%B5-pair-%D0%B8-%D0%B3%D0%B4%D0%B5-%D0%B8%D1%81%D0%BF%D0%BE%D0%BB%D1%8C%D0%B7%D0%BE%D0%B2%D0%B0%D1%82%D1%8C
// https://gcc.gnu.org/onlinedocs/libstdc++/manual/pairs.html

pair <Priority, str50> MaxHeap::extractTop() {
    pair<Priority, str50> p; 

    if (isEmpty()) 
        cout << "No top found, heap is empty\n";
    else {
        p.first = heap[0].getKey();
        p.second = heap[0].getValue();
        heap[0] = heap[clen-1];
        clen--;
        siftDown(0);
    }
    
    return p;
}

pair<Priority, str50> MaxHeap::getTop() const {
    pair<Priority, str50> p;

    if (isEmpty()) {
        cout << "No top found, heap is empty\n";
    }
    else {
        p.first = heap[0].getKey();
        p.second = heap[0].getValue();
    }

    return p;
}

int MaxHeap::curLen() const {
    return clen;
}

MaxHeap::~MaxHeap() {
    delete[] heap;
    heap = nullptr;
}


void commands(MaxHeap& h) {
    bool f = 1;

    char comnd[20];
    char k_str[20];
    char v[50];

    // cout << "comands available:\ninsert(key=LOW, value="")\nremove(index)\ngetTop()\nextracTop()\nsize()\nisEmpty()\nexit" << endl;
    // cout << "Exapmples of commands:\ninsert LOW (or low) bubu\nremove 5\nothers without params\n" << endl;

    while (f) {
        cin >> comnd;

        if (strcmp(comnd, "insert") == 0) {
            cin >> k_str >> v;
            h.insert(stringToPriority(k_str), v);
        }
        else if (strcmp(comnd, "getTop") == 0) {
            pair<Priority, str50> p = h.getTop();
            cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl;
        }
        else if (strcmp(comnd, "extractTop") == 0) {
            pair <Priority, str50> p = h.extractTop();
            cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl;
        }
        else if (strcmp(comnd, "curLen") == 0) {
            cout << h.curLen() << endl;
        }
        else if (strcmp(comnd, "isEmpty") == 0) {
            cout << (h.isEmpty() ? "Empty" : "Not empty") << endl;
        }
        else if (strcmp(comnd, "exit") == 0) {
            cout << "work ended\n" << endl;
            f = 0;
        }
        else {
            cout << "unknown command, enter another" << endl;
        }
    }
}
