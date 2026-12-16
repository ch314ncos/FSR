#include "src.hpp"
#include <stdexcept>
#include <cstdio>
#include <string.h>

// -------------------- T -----------------------------
template<class T>
Queue<T>::Node::Node(const T& v) 
    : value(v), next(nullptr)
{}

template<class T>
Queue<T>::Queue() 
    : head(nullptr), tail(nullptr)
{}

template<class T>
Queue<T>::~Queue() {
    clear();
}

template<class T>
void Queue<T>::clear() {
    while (head != nullptr) {
        Node* tmp = head->next;
        delete head;
        head = tmp;
    }
    tail = nullptr;
}


template<class T>
void Queue<T>::pushBack(const T& v) {
    Node* node = new Node(v);
    if (head == nullptr) 
        head = tail = node;
    else {
        tail->next = node;
        tail = tail->next;
    }
}

template<class T>
bool Queue<T>::isEmpty() const {
    return (head == nullptr) && (tail == nullptr);
}

template<class T>
T Queue<T>::extractFront() {
    if (isEmpty())
        throw "Cannot extractFront on empty queue";

    Node* tmp = head;
    T res = head->value;
    
    head = head->next;

    if(head == nullptr)
        tail = nullptr;

    delete tmp;

    return res;
}

template<class T>
T& Queue<T>::getFront() {
    if (isEmpty())
        throw "Cannot getFront on empty queue";

    return head->value;
}

// template<class T>
// Queue<T>::Queue(const Queue& other) 
//     : Queue()
// {
//     Node* tmp = other.head;
//     while (tmp != nullptr) {
//         pushBack(tmp->value);
//         tmp = tmp->next;
//     }
// }

// template<class T>
// Queue<T>& Queue<T>::operator=(const Queue& other) {
//     if (this != &other) {
//         Queue tmp(other);
//         *this = std::move(tmp);
//     }

//     return *this;
// }

// template<class T>
// Queue<T>::Queue(Queue&& other) 
//     : head(other.head), tail(other.tail)
// {
//     other.head = other.tail = nullptr;
// }

// template<class T>
// Queue<T>& Queue<T>::operator=(Queue&& other) {
//     if (this != &other) {    
//         clear();

//         head = other.head;
//         tail = other.tail;

//         other.head = other.tail = nullptr;
//     }

//     return *this;
// }

// ---------------------- T* ----------------------------

template<class T>
Queue<T*>::Node::Node(T* v) 
    : value_ptr(v), next(nullptr)
{
    if (v == nullptr)
        throw std::invalid_argument("Pointer must not be nullptr");
}

template<class T>
Queue<T*>::Queue() 
    : head(nullptr), tail(nullptr)
{}

template<class T>
Queue<T*>::~Queue() {
    clear();
}

template<class T>
void Queue<T*>::clear() {
    while (head != nullptr) {
        Node* tmp = head->next;
        // но тут же мб по value_ptr лежал укзаатель и тд, что в таком случае делать
        delete head->value_ptr; 
        delete head;
        head = tmp;
    }
    tail = nullptr;
}


template<class T>
void Queue<T*>::pushBack(T* v) {
    Node* node = new Node(v);
    if (isEmpty()) 
        head = tail = node;
    else {
        tail->next = node;
        tail = tail->next;
    }
}

template<class T>
bool Queue<T*>::isEmpty() const {
    return (head == nullptr) && (tail == nullptr);
}

template<class T>
T* Queue<T*>::extractFront() {
    if (isEmpty())
        throw std::out_of_range("Cannot extractFront on empty queue");

    Node* tmp = head;
    T* res = head->value_ptr;
    
    head = head->next;

    if(head == nullptr)
        tail = nullptr;

    delete tmp;

    return res;
}

template<class T>
T* Queue<T*>::getFront() {
    if (isEmpty())
        throw std::out_of_range("Cannot getFront on empty queue");

    return head->value_ptr;
}

// template<class T>
// Queue<T*>::Queue(const Queue& other) 
//     : Queue()
// {
//     Node* tmp = other.head;
//     while (tmp != nullptr) {
//         T* ptr = new T(*(tmp->value_ptr));
//         try { pushBack(ptr); }
//         catch (...) { 
//             delete ptr;
//             throw;
//             // если не удалось вставить, то освбождаем ptr, удаляем все что успели вставить (свертывание стека), кидаем не удалось сделать копирование - тот же bad_alloc
//         }

//         // будет новый массив указателей на старые данные, мб двойное обращение хз как назвать
//         // pushBack(tmp->value); 
//         tmp = tmp->next;
//     }
// }

// template<class T>
// Queue<T*>& Queue<T*>::operator=(const Queue& other) {
//     if (this != &other) {
//         // если вызвать просто clear то в процессе прохода по циклу мб bad_alloc, а данные уже удалили 
//         // чтобы избежать сначала сделаем копию, если все четко перекинем указатели
//         Queue tmp(other); 
//         *this = std::move(tmp);
//     }

//     return *this;
// }

// template<class T>
// Queue<T*>::Queue(Queue&& other) 
//     : head(other.head), tail(other.tail)
// {
//     other.head = other.tail = nullptr;
// }

// template<class T>
// Queue<T*>& Queue<T*>::operator=(Queue&& other) {
//     if (this != &other) {    
//         clear();

//         head = other.head;
//         tail = other.tail;

//         other.head = other.tail = nullptr;
//     }

//     return *this;
// }

// ------------------------------ Student ----------------------------

Student::Student(int id, int age, const char* s) 
    : id(id), age(age)
{
    if (id < 0 || age < 1 || s == nullptr || strlen(s) >= sizeof(name))
        throw std::invalid_argument("Wrong input data student");

    snprintf(name, sizeof(name), "%s", s);
}

const char* Student::getName() const { return name; }
int Student::getID() const { return id; }
int Student::getAge() const { return age; }

Queue<Student>::Node::Node(const Student& st) 
    : value(st), next(nullptr)
{}

Queue<Student>::Queue()
    : head(nullptr), tail(nullptr)
{}

Queue<Student>::~Queue() {
    clear();
}

void Queue<Student>::clear() {
    while (head != nullptr) {
        Node* tmp = head->next;
        delete head;
        head = tmp;
    }
    tail = nullptr;
}

void Queue<Student>::pushBack(const Student& v) {
    Node* node = new Node(v);
    if (isEmpty()) 
        head = tail = node;
    else {
        tail->next = node;
        tail = tail->next;
    }
}

bool Queue<Student>::isEmpty() const {
    return (head == nullptr) && (tail == nullptr);
}

Student Queue<Student>::extractFront() {
    if (isEmpty())
        throw "Cannot extractFront on empty queue";

    Node* tmp = head;
    Student res = head->value;
    
    head = head->next;

    if(head == nullptr)
        tail = nullptr;

    delete tmp;

    return res;
}

int Queue<Student>::getFront() {
    if (isEmpty())
        throw "Cannot getFront on empty queue";

    return head->value.getID();
}

int Queue<Student>::getBack() {
    if (isEmpty())
        throw "Cannot getFront on empty queue";

    return tail->value.getID();
}

Queue<Student>::Queue(const Queue& other) 
    : Queue()
{
    Node* tmp = other.head;
    while (tmp != nullptr) {
        pushBack(tmp->value);
        tmp = tmp->next;
    }
}

Queue<Student>& Queue<Student>::operator=(const Queue& other) {
    if (this != &other) {
        Queue tmp(other);
        *this = std::move(tmp);
    }

    return *this;
}

Queue<Student>::Queue(Queue&& other) 
    : head(other.head), tail(other.tail)
{
    other.head = other.tail = nullptr;
}

Queue<Student>& Queue<Student>::operator=(Queue&& other) {
    if (this != &other) {    
        clear();

        head = other.head;
        tail = other.tail;

        other.head = other.tail = nullptr;
    }

    return *this;
}

Student* Queue<Student>::findById(int id) {
    Node* tmp = head;

    while (tmp != nullptr) {
        if (tmp->value.getID() == id)
            return &tmp->value;

        tmp = tmp->next;
    }

    return nullptr;
}
