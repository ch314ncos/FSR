#include <iostream>
#include <string.h>

/*
Особеннтости реализации:
1. если ключ введен некорренктно или вообще не то значение ключа при вставке, то становится LOW

Идеи:
перегрузить cout для кучи


Подумать:
В самом классе Error мб UB если в констур преобразования подать строку больше 100 сиволов - не знаю пока как фиксить, так как замкнутый круг будет, 
но думаю уже не стоит так запариваться. Ну и аналогичная проблема с UB при больше 50 в commands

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



enum ErrorCodes {
    AllGood, 
    TopOnEmptyHeap
};

const char* errorCodesToString (ErrorCodes er) {
    if (er == TopOnEmptyHeap) return "TopOnEmptyHeap";
    else return "AllGood";
}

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

class MaxHeap {
    
    class Node {
        Priority key;
        str50 value;

    public:
        // конструктор с >= 2 арг со значениями по умолчанию
        Node(Priority k=LOW, const char* v=""): key(k) { value = str50(v); }

        Priority getKey() const { return key; }
        str50 getValue() const { return value; }
    };

    int cpct, clen; // capacity, current length
    Node *heap; 

    void resizeHeap() {
        int new_cpct = cpct * 2;
        if (cpct == 0) 
            new_cpct = 1;
        
        Node* new_heap = new Node[new_cpct];
        for (int i = 0; i < clen; i++) 
            new_heap[i] = heap[i];
        
        delete[] heap;
        heap = new_heap;
        cpct = new_cpct;
    }

    void swapNodes(int i, int j) { 
        Node tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
    }

    void siftUp(int idx) {
        bool f = 1;
        while (idx && f) {
            int par = (idx-1)/2;

            if ( (f = (heap[par].getKey() < heap[idx].getKey())) ) {
                swapNodes(idx, par);
                idx = par;
            }
        }
    }

    void siftDown(int idx) {
        int f = 1;
        // считаем что idx изначально вводится верно то есть < clen, а дальше проверка не нужна так как idx=largest < clen 
        while (f) {     
            int left = 2*idx + 1;
            int right = 2*idx + 2;

            int largest = idx;
            
            if (left < clen && heap[left].getKey() > heap[largest].getKey())
                largest = left;

            if (right < clen && heap[right].getKey() > heap[largest].getKey())
                largest = right;

            if ( (f = !(largest == idx)) ) {
                swapNodes(idx, largest);
                idx = largest;
            }
        }
    }
    
public:

    explicit MaxHeap(int capacity=0) 
        : cpct(capacity), clen(0)
    {
        if (capacity < 0) cpct = 0;
        heap = new Node[cpct];
    }

    // https://stackoverflow.com/questions/3279543/what-is-the-copy-and-swap-idiom 
    // https://stackoverflow.com/questions/5695548/public-friend-swap-member-function
    // friend void swap(MaxHeap& first, MaxHeap& second);

    MaxHeap(const MaxHeap& other)
        : cpct(other.cpct), clen(other.clen)
    {
        heap = new Node[cpct];
        
        for (int i=0; i<clen; i++) 
            heap[i] = other.heap[i];
        
    }

    // MaxHeap& operator=(MaxHeap other) {
    //     swap(*this, other);
        
    //     return *this;
    // }

    MaxHeap& operator=(const MaxHeap& other) {
        cpct = other.cpct;
        clen = other.clen;
        heap = new Node[cpct];
        
        for (int i=0; i<clen; i++) 
            heap[i] = other.heap[i];

        return *this;
    }

    // MaxHeap(MaxHeap&& other)
    //     : cpct(0), clen(0), heap(nullptr)
    // {
    //     swap(*this, other);
    // }

    // конструктор перемещения
    MaxHeap(MaxHeap&& other)
        : cpct(other.cpct), clen(other.clen), heap(other.heap)
    {
        other.cpct = 0;
        other.clen = 0;
        other.heap = nullptr;
    }

    MaxHeap& operator=(MaxHeap&& other) {
        if (this != &other) {
            cpct = other.cpct; 
            clen = other.clen; 
            heap = other.heap;
    
            other.cpct = 0;
            other.clen = 0;
            other.heap = nullptr;
        }

        return *this;
    }

    void insert(Priority key, const char* value="") {
        if (clen == cpct) resizeHeap();

        heap[clen] = Node(key, value);
        siftUp(clen);
        clen++;
    }

    // https://en.cppreference.com/cpp/utility/pair
    // https://learn.microsoft.com/ru-ru/cpp/standard-library/pair-structure?view=msvc-170 структура класса msvc
    // https://ru.stackoverflow.com/questions/228541/%D0%A7%D1%82%D0%BE-%D1%82%D0%B0%D0%BA%D0%BE%D0%B5-pair-%D0%B8-%D0%B3%D0%B4%D0%B5-%D0%B8%D1%81%D0%BF%D0%BE%D0%BB%D1%8C%D0%B7%D0%BE%D0%B2%D0%B0%D1%82%D1%8C
    // https://gcc.gnu.org/onlinedocs/libstdc++/manual/pairs.html

    ErrorCodes extractTop(pair <Priority, str50> &p) {
        ErrorCodes er; 

        if (isEmpty()) er = TopOnEmptyHeap;
        else {
            er = AllGood;

            p = {heap[0].getKey(), heap[0].getValue()}; 

            heap[0] = heap[clen-1];
            clen--;
            siftDown(0);
        }

        
        return er;
    }

    ErrorCodes getTop(pair<Priority, str50> &p) const {
        ErrorCodes er; 

        if (isEmpty()) er = TopOnEmptyHeap;
        else {
            er = AllGood;

            p = {heap[0].getKey(), heap[0].getValue()};
        }

        return er;
    }

    bool  isEmpty() const { return clen == 0; }

    int curLen() const { return clen; }

    ~MaxHeap() {
        delete[] heap;
        heap = nullptr;
    }
};

void commands(MaxHeap& h) {
    bool f = 1;

    char comnd[20];
    char k_str[20];
    char v[50];

    cout << "commands available:\ninsert(key=LOW, value="")\nremove(index)\ngetTop()\nextracTop()\nsize()\nisEmpty()\nexit" << endl;
    cout << "Exapmples of commands:\ninsert LOW (or low) bubu\nremove 5\nothers without params\n" << endl;

    while (f) {
        cin >> comnd;

        if (strcmp(comnd, "insert") == 0) {
            cin >> k_str >> v;
            h.insert(stringToPriority(k_str), v);
        }
        else if (strcmp(comnd, "getTop") == 0) {
            pair <Priority, str50> p;
            ErrorCodes er = h.getTop(p);

            if (er == AllGood) 
                cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl;
            else
                cout << errorCodesToString(er) << endl;
        }
        else if (strcmp(comnd, "extractTop") == 0) {
            pair <Priority, str50> p;
            ErrorCodes er = h.extractTop(p);

            if (er == AllGood) 
                cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl;
            else
                cout << errorCodesToString(er) << endl;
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

// void swap(MaxHeap& first, MaxHeap& second) { 
//     MaxHeap::Node* h_tmp = first.heap;
//     int clen_tmp = first.clen;
//     int cpct_tmp = first.cpct;

//     first.heap = second.heap;
//     first.clen = second.clen;
//     first.cpct = second.cpct;

//     second.heap = h_tmp;
//     second.clen = clen_tmp;
//     second.cpct = cpct_tmp;
// }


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
    //     pair<Priority, str50> p;  
    //     ErrorCodes er = stress_h.extractTop(p);
    //     // pair<Priority, str50> p = stress_h.extractTop(p);

    //     if (er == AllGood && strcmp(p.second.getStr(), "test") != 0) {
    //         cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl; 
    //         cout << "Time when it was reached is " << i << endl;
    //     }  
    // }

    // cout << "\ncurrlen after multi extractTop "<< stress_h.curLen() << endl;

    // commands(stress_h);

    // MaxHeap h;
    // cout << "1st time h" << endl;
    // commands(h);

    // использование конструктора копирования
    // MaxHeap h2 = h;
    // // MaxHeap h2(h); 

    // commands(h2);
    
    // cout << "h again" << endl;

    // commands(h);

    MaxHeap h;
    cout << "1st time h" << endl;
    commands(h);

    // использование конструктора перемещения
    MaxHeap h3 = h; // move() перемещает объект в тип xvalue 
    // MaxHeap h3(move(h));

    commands(h3);

    cout << "h after move constructor" << endl;

    commands(h); // должна быть пустой

    return 0;
}


// пордок компиляции g++ src.hpp src.cpp main.cpp






// столяров с. 106 п. 4.6 
// class Error {
//     char message[100];

// public: 
//     explicit Error(const char* message) {
//         strcpy(this->message, message); // привет Нилу
//     } 
    
//     // автоматически созданного конструктора копирования достаточно, так как рассматриваемый класс не Union, 
//     // поэтому поэлементное копирование, а так как не указатель в поле, а именно массив чаров, то именно глубокое копирование массива будет
//     // https://en.cppreference.com/cpp/language/copy_constructor/ секция про implicit defined и declared. 
//     // For non-union class types, the constructor performs full member-wise copy of the object's direct base subobjects and member subobjects, in their initialization order, using direct initialization.

//     const char* getMessage() const { return message; }
// };

// pair <Priority, str50> extractTop() {
//         if (isEmpty()) 
//             throw Error("Heap is empty. Method extractTop is prohibited. Use any other.");

//         pair<Priority, str50> p = {heap[0].getKey(), heap[0].getValue()}; 

//         heap[0] = heap[clen-1];
//         clen--;
//         siftDown(0);
        
//         return p;
//     }

//     pair<Priority, str50> getTop() const {
//         if (isEmpty()) 
//             throw Error("Heap is empty. Method getTop is prohibited. Use any other.");

//         pair<Priority, str50> p = {heap[0].getKey(), heap[0].getValue()}; 
    
//         return p;
//     }


// else if (strcmp(comnd, "getTop") == 0) {
//             // столяров с.106 п. 4.6 
//             try {
//                 pair<Priority, str50> p = h.getTop();
//                 cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl;
//             }
//             catch (const Error& e) {
//                 cout << e.getMessage() << endl;
//             }

//             // pair <Priority, str50> p = h.getTop();
//             // cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl;
//         }
//         else if (strcmp(comnd, "extractTop") == 0) {
//             // столяров c. 106 п. 4.6
//             try {
//                 pair <Priority, str50> p = h.extractTop();
//                 cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl;
//             }
//             catch (const Error& e) {
//                 cout << e.getMessage() << endl;
//             }

//             // pair <Priority, str50> p = h.extractTop();
//             // cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl;
//         }