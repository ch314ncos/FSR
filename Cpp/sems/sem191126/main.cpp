#include <iostream>
#include <stdexcept> // https://en.cppreference.com/cpp/header/stdexcept

template<class T>
class my_container {
    T* array;
    int size, capacity;
public:
    explicit my_container(int);
    ~my_container();
    my_container(const my_container<T>&);
    my_container(my_container<T> &&);
    const my_container<T>& operator=(const my_container<T>&); // почему ссылка на константу
    const my_container<T>& operator=(my_container<T>&&);

    T& operator[](int);
    const T& operator[](int) const; // для <<

    void push_back(T);
    void swap(int, int);
    void resize(int);
    int get_size() const;
};

template<class T>
std::istream& operator>>(std::istream&, my_container<T>&);

template<class T>
std::ostream& operator<<(std::ostream&, const my_container<T>&);

template<class T>
my_container<T>::my_container(int sz)
    : size(sz), capacity(sz)
{
    if (sz < 0)
        throw std::invalid_argument("size must not be below 0");
    array = new T[capacity] {}; 
}

template<class T>
my_container<T>::~my_container() {
    delete [] array;
    array = nullptr;
    size = capacity = 0;
}


template<class T>
my_container<T>::my_container(const my_container<T>& other) 
    : size(other.size), capacity(other.capacity)    
{
    array = new T[capacity];

    for (int i=0; i<size; i++) 
        array[i] = other.array[i];
}

template<class T>
const my_container<T>& my_container<T>::operator=(const my_container<T>& other) {
    if (this != &other) {
        delete [] array;

        size = other.size;
        capacity = other.capacity;

        array = new T[capacity];

        for (int i=0; i<size; i++) 
            array[i] = other.array[i];
    }

    return *this;
}

template<class T>
my_container<T>::my_container(my_container<T>&& other)
    : array(other.array), size(other.size), capacity(other.capacity)  
{
    other.size = 0;
    other.capacity = 0;
    other.array = nullptr;
}

template<class T>
const my_container<T>& my_container<T>::operator=(my_container<T>&& other) {
    if (this != &other) {
        delete [] array;

        size = other.size;
        capacity = other.capacity;
        array = other.array;

        other.capacity = 0;
        other.size = 0;
        other.array = nullptr;
    }

    return *this;
}

template<class T>
T& my_container<T>::operator[](int n) {
    if (size == 0) // не эквивалентно что array = nullptr, но обращаться все равно нет смысла
        throw std::out_of_range("Cannot subscript: container is empty");
    else if (n < -size || n >= size) 
        throw std::out_of_range("Cannot subscript: index out of range");

    //( (0 <= n && n < size) || (-size <= n && n <= -1) ) 
    return array[(size + n) % size]; 
}
// почитать про stdexcept

template<class T> // дублирование(
const T& my_container<T>::operator[](int n) const{ 
    if (size == 0) // не эквивалентно что array = nullptr, но обращаться все равно нет смысла
        throw std::out_of_range("Cannot subscript: container is empty");
    else if (n < -size || n >= size) 
        throw std::out_of_range("Cannot subscript: index out of range");

    //( (0 <= n && n < size) || (-size <= n && n <= -1) ) 
    return array[(size + n) % size]; 
}
// внутри константного метод this - const my_container<T>*, поэтому вызов неконстантного [] не сделать

// ограничение на T - должен иметь конструкторы по умолчанию + присваивание
template<class T> 
void my_container<T>::resize(int n) { 
    if (n < 0) {
        throw std::invalid_argument("Size must not be below 0");
    }
    else if (n == 0) {
        delete [] array;
        size = capacity = 0;
        array = nullptr;
    }
    else if (n != size){
        if (n > capacity) {
            T* new_array = new T[2*n];
            
            for(int i = 0; i < size; ++i) {
                new_array[i] = array[i];
            }

            delete [] array;
            array = new_array;
            capacity = 2 * n;
        }

        if (size < n) {
            for (int i = size; i < n; ++i)
                array[i] = T{}; // временный объект с инициализацией пустым списком, мб T()
        }

        size = n;
    }
}

template<class T>
void my_container<T>::push_back(T e) {
    resize(size + 1);
    array[size - 1] = e;
}

template<class T>
void my_container<T>::swap(int i, int j) {
    T tmp = operator[](i);
    operator[](i) = operator[](j);
    operator[](j) = tmp;
}

template<class T>
int my_container<T>::get_size() const {
    return size;
}

template<class T>
std::istream& operator>>(std::istream& is, my_container<T>& mc) {
    int sz;
    is >> sz; // капасити само станет нужного размера
    mc.resize(sz);
    for (int i=0; i < sz; ++i) {
        is >> mc[i];
    }

    return is;
}

template<class T>
std::ostream& operator<<(std::ostream& os, const my_container<T>& mc) {
    // для mc - нужен константный метод []
    int s = mc.get_size();
    for (int i=0; i < s; ++i) {
        os << mc[i] << (i == s-1 ? '\n' : ' ');
    }

    return os;
}
