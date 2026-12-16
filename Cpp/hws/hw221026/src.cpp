#include <iostream>
#include "src.hpp"
#include <string.h>




using namespace std;

Error::Error(const char* m) {
    snprintf(message, sizeof(message), "%s", m);
}
// в отличие от strcpy позволяет избежать ub

const char* Error::getMessage() const {
    return message;
}

InvalidArgument::InvalidArgument(int wv, const char* m)
    : Error(m)
{
    snprintf(message, sizeof(message), 
        "Problem value: %d. Message: %s.\n", wv, m);
}

FileError::FileError(const char* fn, const char* m)
    : Error(m) 
{
    snprintf(message,
        sizeof(message), 
        "Problem value: %s. Message: %s.\n", fn, m);
}

void DynArray::resizeArray() {
    int new_cpct = cpct * 2;
    if (cpct == 0) 
        new_cpct = 1;
    
    double* new_array = new double[new_cpct]; // может быть std::bad_alloc  
    for (int i = 0; i < clen; i++) 
        new_array[i] = array[i];
    
    delete[] array;
    array = new_array;
    cpct = new_cpct;
}

DynArray::DynArray(unsigned int cpct)
    : cpct(cpct), clen(0)
{
    if (cpct != 0) {
        array = new double[cpct];
    }
    else array = nullptr;
}

DynArray::DynArray(const DynArray& other) {
    cpct = other.cpct;
    clen = other.clen;

    array = new double[cpct];

    for (int i = 0; i < clen; ++i) 
        array[i] = other.array[i];
}

DynArray& DynArray::operator=(const DynArray& other) {
    if (this != &other) {
        cpct = other.cpct;
        clen = other.clen;

        delete [] array; // на случай если уже существующий перезаписываю
        array = new double[cpct];

        for (int i = 0; i < clen; ++i) 
            array[i] = other.array[i];
    }

    return *this;
}

double DynArray::operator[](unsigned int i) const { 
    if (!this->has(i)) throw InvalidArgument(i, "Index out of range");
    
    return array[i];
}

bool DynArray::has(unsigned int i) const {
    if (i >= clen) return false;
    return true; 
}

void DynArray::insert(double x) {
    if (clen == cpct) resizeArray();
    array[clen++] = x;
}

bool DynArray::isEmpty() const {
    return clen == 0;
}

int DynArray::getClen() const {
    return clen;
}

DynArray::~DynArray() {
    delete[] array;
    array = nullptr;
    cpct = 0;
    clen = 0;
}

Laguerre::Node::Node(double x) 
    : x(x), next(nullptr), poly(DynArray())
{
    poly.insert(1);
    poly.insert(1 - x);
}

double Laguerre::Node::calc(double x, int n) {
    int hpw = poly.getClen() - 1; // highest power 

    if (n < 0) throw InvalidArgument(n, "The power of Laguerre polynom must not be below 0");
    // так как в конструкторе Node подготовили базу для рекурентной формулы, 
    // то уже знаем hpw >= 1

    // случай n <= hpw не нужно рассматривать, так как условие for сразу false будет 
    
    for (int i = hpw+1; i <= n; i++) {
        double val = ((2 * i - 1- x) * poly[i-1] - (i - 1) * poly[i-2]) / i;
        poly.insert(val);
    }

    hpw = n; // в целом не нужно, но пускай будет

    return poly[n];
}

Laguerre::Laguerre()
    : head(nullptr), tail(nullptr)
{}

double Laguerre::calc(double x, int n) {
    double res;
    Node* tmp = head;
    while (tmp && tmp->x != x) tmp = tmp->next;

    if (tmp != nullptr) { // для читаемости
        res = tmp->calc(x, n);
    } 
    else {
        Node* node = new Node(x);
        if (head == nullptr) {
            head = tail = node;
        } 
        else {
            tail->next = node;
            tail = tail->next;
        } 

        res = tail->calc(x, n);
    }

    return res;
}

Laguerre::~Laguerre() {
    Node* tmp = head;
    while (tmp) {
        Node* n = tmp->next; 
        delete tmp;
        tmp = n;
    }

    head = tail = nullptr;
}






// Laguerre::Node::Node(const Node& other) {
//     if (this != &other) {
//         x = other.x;
//         next = other.next;
//         poly = other.poly;
//     }
// }

// Laguerre::Node& Laguerre::Node::operator=(const Node& other){
//     if (this != &other) {
//         x = other.x;
//         next = other.next;
//         poly = other.poly;
//     }

//     return *this;
// }


// проблема, что в polys храняться только для одного значения x данные, хэш таблица нужна
// double PolyLagger(double x, int n) {
//     static DynArray polys;

//     if ( polys.isEmpty() ) {
//         polys.insert(1);
//         polys.insert(1-x);
//     } 
//     else if ( fabs(polys[1] - (1 - x)) > 1e-6) { // так как другой x перезаписываем уже существующие значения новыми
//         polys[1] = 1 - x; 
//         for (int i=2; i <= n; ++i) { // проблема если clen < n
//             double value = ((2 * i - 1- x) * polys[i-1] - (i - 1) * polys[i-2]) / i;

//             if (i >= polys.getClen()) 
//                 polys.insert(value);
//             else 
//                 polys[i] = value;

//         }

//     }
//     else { // получили тот же x поэтому считаем последовательно до n пропуская уже посчитанные
//         for (int i = 2; i <= n; ++i) {
//             double value = ((2 * i - 1- x) * polys[i-1] - (i - 1) * polys[i-2]) / i;

//             if ( !polys.has(i) ) {
//                 polys.insert(value);
//             }
//         }
//     }




//     return polys[n];
// }

// class PolyLagger {

// }


 