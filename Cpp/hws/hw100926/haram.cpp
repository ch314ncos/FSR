#include <iostream>
#include <string.h>



/*
Особеннтости реализации:
1. если ключ введен некорренктно или вообще не то значение ключа при вставке, то становится LOW


Идеи:
перегрузить cout для кучи
*/



// using директива https://cpp-kt.github.io/cpp-notes/16_namespaces_using_adl.html
using namespace std;

enum Priority {
    LOW,
    NORMAL,
    MEDIUM,
    IMPORTANT,
    HIGH,
    CRITICAL,
    EMERGENCY
};


// struct str50 {
//     char value[50];
// };




class Node {
    Priority key;
    char value[50];
    // const char* value;

public:
    // конструктор с >= 2 арг со значениями по умолчанию
    Node(Priority k=LOW, const char v[]="DefValue"): key(k) {
        strcpy(value, v);
    }

    Priority getKey() const {
        return key;
    }

    // array decay
    // https://www.geeksforgeeks.org/cpp/what-is-array-decay-in-c-how-can-it-be-prevented/
    const char* getValue() {
        return value;
    }
};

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

Priority stringToPriority(const char s[]) {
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

class MaxHeap {
    int cpct, clen; // capacity, current length
    Node *heap; 

    void resizeHeap() {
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

    void swapNodes(int i, int j) { // можно написать через ссылки, но смысл
        Node tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
    }

    void siftUp(int idx) {
        bool f=1;
        while (idx && f) {
            int par = (idx-1)/2;

            if (f = (heap[par].getKey() < heap[idx].getKey())) {
                swapNodes(idx, par);
                idx = par;
            }
        }
    }

    void siftDown(int idx) {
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

            if (f = !(largest == idx)) {
                swapNodes(idx, largest);
                idx = largest;
            }
        }
    }
    
public:
    // конструктор преобразования но нет смысла такого + по умолчанию
    explicit MaxHeap(int capacity=0) 
        : cpct(capacity), clen(0)
    {
        heap = new Node[cpct];
    }

    // глубокое копирование
    MaxHeap(const MaxHeap& other)
        : cpct(other.cpct), clen(other.clen)
    {
        heap = new Node[cpct];
        
        for (int i=0; i<clen; i++) {
            heap[i] = other.heap[i];
        }  
    }

    // конструктор перемещения
    MaxHeap(MaxHeap&& other)
        : cpct(other.cpct), clen(other.clen), heap(other.heap)
    {
        other.cpct = 0;
        other.clen = 0;
        other.heap = nullptr;
    }

    void insert(Priority key, const char value[]="DefValue") {
        if (clen == cpct) resizeHeap();

        heap[clen] = Node(key, value);
        siftUp(clen);
        clen++;
    }

    bool isEmpty() {
        return clen == 0;
    }

    Node* getHeap() {
        return heap;
    }


    // https://en.cppreference.com/cpp/utility/pair
    // https://learn.microsoft.com/ru-ru/cpp/standard-library/pair-structure?view=msvc-170 структура класса msvc
    // https://ru.stackoverflow.com/questions/228541/%D0%A7%D1%82%D0%BE-%D1%82%D0%B0%D0%BA%D0%BE%D0%B5-pair-%D0%B8-%D0%B3%D0%B4%D0%B5-%D0%B8%D1%81%D0%BF%D0%BE%D0%BB%D1%8C%D0%B7%D0%BE%D0%B2%D0%B0%D1%82%D1%8C
    // https://gcc.gnu.org/onlinedocs/libstdc++/manual/pairs.html

    pair <Priority, const char*> extractTop() {
        //Node top = Node();
        // pair<Priority, str50> p;
        // p = {LOW, "DefValue"};
        pair<Priority, const char*> p; 

        if (isEmpty()) 
            cout << "No top found, heap is empty\n";
        else {
            p.first = heap[0].getKey();
            // strcpy(p.second.value, heap[0].getValue());
            p.second = heap[0].getValue();
            heap[0] = heap[clen-1];
            clen--;
            siftDown(0);
        }
        // проблема что при вызове на пустой куче
        // строка ввод следующей команды не переносится

        // причина что second получает адрес, а не значение по нему, поэтому после перезаписи clen-1, уже значение другое
        return p;
    }

    pair<Priority, const char*> getTop() {
        // Node top = Node();
        // pair<Priority, str50> p;
        pair<Priority, const char*> p;
        // p = {LOW, "DefValue"};

        if (isEmpty()) {
            cout << "No top found, heap is empty\n";
        }
        else {
            p.first = heap[0].getKey();
            // strcpy(p.second.value, heap[0].getValue());
            p.second = heap[0].getValue();
        }

        return p;
    }

    int curLen() {
        return clen;
    }

    void remove(int idx) {
        if (idx >= clen || idx < 0) 
            cout << "Cannot remove item, wrong index\n";
        else {
            heap[idx] = heap[clen-1];
            clen--;

            if (idx < clen) { // случай если последний удалять, чтобы за кучу не выйти
                if (idx > 0) {
                    int par = (idx - 1) / 2;
    
                    if (heap[idx].getKey() > heap[par].getKey())
                        siftUp(idx);
                    else
                        siftDown(idx);
                }
                else siftDown(idx);     
            }
        }
    }

    ~MaxHeap() {
        delete[] heap;
        heap = nullptr;
    }
};

void commands(MaxHeap& h) {
    bool f = 1;
    int idx;

    char comnd[20];
    char k_str[20];
    char v[50];

    cout << "comands available:\ninsert(key=LOW, value="")\nremove(index)\ngetTop()\nextracTop()\nsize()\nisEmpty()\nexit" << endl;
    cout << "Exapmples of commands:\ninsert LOW (or low) bubu\nremove 5\nothers without params\n" << endl;

    while (f) {
        cin >> comnd;

        if (strcmp(comnd, "insert") == 0) {
            cin >> k_str >> v;
            h.insert(stringToPriority(k_str), v);
        }
        else if (strcmp(comnd, "remove") == 0) {
            cin >> idx;
            h.remove(idx);
        }
        else if (strcmp(comnd, "getTop") == 0) {
            // https://en.cppreference.com/cpp/language/auto
            // auto [key, value] = h.getTop();
            // pair<Priority, str50> p = h.getTop();
            pair<Priority, const char*> p = h.getTop();
            cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second << endl;
        }
        else if (strcmp(comnd, "extractTop") == 0) {
            // auto [key, value] = h.extractTop();
            // pair <Priority, str50> p = h.extractTop(); 
            pair <Priority, const char*> p = h.extractTop();
            cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second << endl;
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

int main() {

    // стресс тест 500к элементов
    MaxHeap stress_h;

    int N=500000;
    for (int i = 0; i < N; i++) {
        Priority p = (Priority)((i * 37 + 17) % 7);
        stress_h.insert(p, "test");
    }
    cout << "stress test finished\n" << endl;

    commands(stress_h);

    int size = stress_h.curLen();
    cout << "currlen before multi extractTop\n" << size << endl;
    // в for как вержнюю границу нельзя передавать вызов функции, так как каждый раз для сравнения вызывается в теле for уменьшеаяется, 
    // поэтому сходится где то посередине
    for (int i=0; i < size; i++) {
        // auto [key, value] = stress_h.extractTop();
        // pair <Priority, str50> p = stress_h.extractTop(); 
        pair<Priority, const char*> p = stress_h.extractTop();

        // не особо информативный вывод, поэтому лучше выводить элементы отличные по значениям от тестовых
        // cout << "Top key: " << top.getKeyAsString() << " and value: " << top.getValue() << endl; 
        // cout << i << endl;

        if (strcmp(p.second, "test") != 0) {
            cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second << endl; 
            cout << "Time when it was reached is " << i << endl;
        }  
        
    }

    cout << "\ncurrlen after multi extractTop "<< stress_h.curLen() << endl;

    commands(stress_h);

    // MaxHeap h;
    // commands(h);

    // // использование конструктора копирования
    // MaxHeap h2 = h ;
    // // MaxHeap h2(h); 
    // commands(h2);

    // // использование конструктора перемещения
    // MaxHeap h3 = move(h); // move() перемещает объект в тип xvalue 
    // // MaxHeap h3(move(h));

    // if (h.getHeap() == nullptr)
    //     cout << "h is now empty, data was transferred " << endl;

    // commands(h3);


    return 0;
}


// пордок компиляции g++ src.hpp src.cpp main.cpp


// ---------------------------------------------------


/*
#include <iostream>
#include <string.h>

#define ERRMAXLEN 200

// using директива https://cpp-kt.github.io/cpp-notes/16_namespaces_using_adl.html
using namespace std;

enum Priority {
    LOW,
    NORMAL,
    MEDIUM,
    IMPORTANT,
    HIGH,
    CRITICAL,
    EMERGENCY
};

// https://metanit.com/cpp/tutorial/6.5.php
// https://en.cppreference.com/cpp/error/exception
// хочу ошибку слишком много для копирования, но в самом классе есть это копирование 
// и может быть ошибка замкнутый кург 

// class Error {
//     char message[ERRMAXLEN];

// public:
//     explicit Error(const char* message) {
//         strcpy(this->message, message);
//     }
//     const char* getMessage() const {return message;}
// };


class str50 {
    char str[50];

public:
    explicit str50(const char* v = "") {
        if (v == nullptr)
            strcpy(str, "");
        else  {
            strncpy(str, v, 50);
            str[49] = '\0';
        }
    }

    // deep copy
    str50(const str50& other) {
        strcpy(str, other.getStr());
    }

    // https://en.cppreference.com/cpp/language/operators
    // https://en.cppreference.com/cpp/language/copy_assignment 
    // без copy-and-swap idiom
    str50& operator=(const str50& other) {
        if (this != &other) 
            strcpy(str, other.getStr());

        return *this;
    }

    const char* getStr() const { 
        return str;
    }
};

class Node {
    Priority key;
    str50 value;

public:
    // конструктор с >= 2 арг со значениями по умолчанию
    Node(Priority k=LOW, const char* v=""): key(k) {
        value = str50(v); 
    }

    Priority getKey() const {
        return key;
    }

    str50 getValue() const {
        return value;
    }
};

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

class MaxHeap {
    int cpct, clen; // capacity, current length
    Node *heap; 

    void resizeHeap() {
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

    void swapNodes(int i, int j) { // можно написать через ссылки, но смысл
        Node tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
    }

    void siftUp(int idx) {
        bool f=1;
        while (idx && f) {
            int par = (idx-1)/2;

            if (f = (heap[par].getKey() < heap[idx].getKey())) {
                swapNodes(idx, par);
                idx = par;
            }
        }
    }

    void siftDown(int idx) {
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

            if (f = !(largest == idx)) {
                swapNodes(idx, largest);
                idx = largest;
            }
        }
    }
    
public:

    // конструктор преобразования но нет смысла такого + по умолчанию
    explicit MaxHeap(int capacity=0) 
        : cpct(capacity), clen(0)
    {
        if (capacity < 0) cpct = 0;
        heap = new Node[cpct];
    }

    // https://stackoverflow.com/questions/3279543/what-is-the-copy-and-swap-idiom 
    // https://stackoverflow.com/questions/5695548/public-friend-swap-member-function
    friend void swap(MaxHeap& first, MaxHeap& second) { 
        Node* h_tmp = first.heap;
        int clen_tmp = first.clen;
        int cpct_tmp = first.cpct;

        first.heap = second.heap;
        first.clen = second.clen;
        first.cpct = second.cpct;

        second.heap = h_tmp;
        second.clen = clen_tmp;
        second.cpct = cpct_tmp;
    }

    MaxHeap(const MaxHeap& other)
        : cpct(other.cpct), clen(other.clen)
    {
        heap = new Node[cpct];
        
        for (int i=0; i<clen; i++) {
            heap[i] = other.heap[i];
        }  
    }

    MaxHeap& operator=(MaxHeap other) {
        swap(*this, other);
        
        return *this;
    }

    MaxHeap(MaxHeap&& other) 
        : clen(0), cpct(0), heap(nullptr)
    {
        swap(*this, other);
    }

    // // конструктор перемещения
    // MaxHeap(MaxHeap&& other)
    //     : cpct(other.cpct), clen(other.clen), heap(other.heap)
    // {
    //     other.cpct = 0;
    //     other.clen = 0;
    //     other.heap = nullptr;
    // }

    // MaxHeap& operator=(MaxHeap&& other) {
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

    void insert(Priority key, const char* value="") {
        if (clen == cpct) resizeHeap();

        heap[clen] = Node(key, value);
        siftUp(clen);
        clen++;
    }

    bool isEmpty() const {
        return clen == 0;
    }


    // https://en.cppreference.com/cpp/utility/pair
    // https://learn.microsoft.com/ru-ru/cpp/standard-library/pair-structure?view=msvc-170 структура класса msvc
    // https://ru.stackoverflow.com/questions/228541/%D0%A7%D1%82%D0%BE-%D1%82%D0%B0%D0%BA%D0%BE%D0%B5-pair-%D0%B8-%D0%B3%D0%B4%D0%B5-%D0%B8%D1%81%D0%BF%D0%BE%D0%BB%D1%8C%D0%B7%D0%BE%D0%B2%D0%B0%D1%82%D1%8C
    // https://gcc.gnu.org/onlinedocs/libstdc++/manual/pairs.html

    pair <Priority, str50> extractTop() {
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

    pair<Priority, str50> getTop() const {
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

    int curLen() const {
        return clen;
    }

    ~MaxHeap() {
        delete[] heap;
        heap = nullptr;
    }
};

void commands(MaxHeap& h) {
    

    bool f = 1;
    int idx;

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

int main() {

    // стресс тест 500к элементов
    // MaxHeap stress_h;

    // int N=500000;
    // for (int i = 0; i < N; i++) {
    //     Priority p = (Priority)((i * 37 + 17) % 7);
    //     stress_h.insert(p, "test");
    // }
    // cout << "stress test finished\n" << endl;

    // commands(stress_h);

    // int size = stress_h.curLen();
    // cout << "currlen before multi extractTop\n" << size << endl;

    // for (int i=0; i < size; i++) {
    //     pair<Priority, str50> p = stress_h.extractTop();

    //     if (strcmp(p.second.getStr(), "test") != 0) {
    //         cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl; 
    //         cout << "Time when it was reached is " << i << endl;
    //     }  
        
    // }

    // cout << "\ncurrlen after multi extractTop "<< stress_h.curLen() << endl;

    // commands(stress_h);

    // MaxHeap h;
    // cout << "1st time h" << endl;
    // commands(h);

    // // использование конструктора копирования
    // MaxHeap h2 = h;
    // // MaxHeap h2(h); 
    // cout << "1st time h2" << endl;
    // commands(h2);

    // int N=50000;
    // for (int i = 0; i < N; i++) {
    //     Priority p = (Priority)((i * 37 + 17) % 7);
    //     h2.insert(p, "test");
    // }
    // cout << "stress test finished\n" << endl;

    // cout << "h2 after insert" << endl;

    // commands(h2);

    // int size = h2.curLen();
    // cout << "currlen before multi extractTop\n" << size << endl;

    // for (int i=0; i < size; i++) {
    //     pair<Priority, str50> p = h2.extractTop();

    //     if (strcmp(p.second.getStr(), "test") != 0) {
    //         cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl; 
    //         cout << "Time when it was reached is " << i << endl;
    //     }  
        
    // }

    // cout << "h2 after extractTop" << endl;

    // commands(h2);
    
    // cout << "h again" << endl;

    // commands(h);

    // использование конструктора перемещения
    // MaxHeap h3 = move(h); // move() перемещает объект в тип xvalue 
    // // MaxHeap h3(move(h));

    // commands(h3);

    // cout << "h after move constructor" << endl;

    // commands(h); // должна быть пустой

    return 0;
}


// пордок компиляции g++ src.hpp src.cpp main.cpp





*/