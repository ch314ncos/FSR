#include <iostream>
#include <stdexcept> // https://en.cppreference.com/cpp/header/stdexcept
#include <cmath>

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

enum Colour
{
    RED, GREEN, BLUE, YELLOW, ORANGE, PURPLE
};

const char* Colour_to_text(Colour c)
{
    switch (c)
    {
    case RED:
        return "RED";
    case GREEN:
        return "GREEN";
    case BLUE:
        return "BLUE";
    case YELLOW:
        return "YELLOW";
    case ORANGE:
        return "ORANGE";
    case PURPLE:
        return "PURPLE";
    default:
        return "UNKNOWN";
    }
}

template <class T>
class colourful_ball
{
private:
    T x, y, z;          // координаты центра
    T radius;
    Colour colour;
public:
    colourful_ball() : x(T{}), y(T{}), z(T{}), radius(T{}), colour(RED) {} // по умолчанию
    colourful_ball(T x, T y, T z, T r, Colour c): x(x), y(y), z(z), radius(r), colour(c) {}

    T get_x() const
    {
        return x;
    }

    T get_y() const
    {
        return y;
    }

    T get_z() const
    {
        return z;
    }

    T get_radius() const
    {
        return radius;
    }

    Colour get_colour() const
    {
        return colour;
    }

    T distance_from_origin() const
    {
        return std::sqrt(x*x + y*y + z*z);
    }
};

template<class T>
std::ostream& operator<<(std::ostream& os, const colourful_ball<T>& b)
{
    os << '{' << '(' << b.get_x() << ' ' << b.get_y() << ' ' << b.get_z() << ')' << ", "
    <<  '(' << b.get_radius() << ' ' << Colour_to_text(b.get_colour()) << ')' << '}';
    return os;
}

template<class T>
std::istream& operator>>(std::istream& is, colourful_ball<T>& b)
{
    T r, x, y, z;
    int c;
    is >> x >> y >> z >> r >> c;
    b = colourful_ball<T>(x, y, z, r, static_cast<Colour>(c));
    return is;
}

template<class T>
struct CmpByRadiusTieColour
{
    bool operator()(const T& a, const T& b) const
    {
        if (a.distance_from_origin() == b.distance_from_origin())
        {
            if (a.get_radius() == b.get_radius())
            {
                return a.get_colour() < b.get_colour();
            }
            else
            {
                return a.get_radius() < b.get_radius();
            }
        }
        else
        {
            return a.distance_from_origin() < b.distance_from_origin();
        }
    }
};

template<class T>
struct CmpByColourTieRadius
{
    bool operator()(const T& a, const T& b) const
    {
        if (a.distance_from_origin() == b.distance_from_origin())
        {
            if (a.get_colour() == b.get_colour())
            {
                return a.get_radius() < b.get_radius();
            }
            else
            {
                return a.get_colour() < b.get_colour();
            }
        }
        else
        {
            return a.distance_from_origin() < b.distance_from_origin();
        }
    }
};

template<class T>
struct StandardLess // просто для int или double
{
    bool operator()(const T& a, const T& b) const
    {
        return a < b;
    }
};

template<class T>
struct StandardbyAbs
{
    bool operator()(const T& a, const T& b) const
    {
        return std::abs(a) < std::abs(b);
    }
};

template <class Container, class Cmp>
void my_sort(Container& c)
{
    Cmp cmp;
    int n = c.get_size();

    for (int i = 1; i < n; i++) {
        int j = i;
        while (j > 0 && cmp(c[j], c[j - 1])) {
            c.swap(j, j - 1);
            j--;
        }
    }
}

int main()
{
    my_container<int> ints(0);
    ints.push_back(5);
    ints.push_back(-3);
    ints.push_back(10);
    ints.push_back(-7);
    ints.push_back(2);
    ints.push_back(-1);

    std::cout << "int before sort:\n" << ints;

    my_sort<my_container<int>, StandardLess<int>>(ints);
    std::cout << "int after StandardLess:\n" << ints;

    my_sort<my_container<int>, StandardbyAbs<int>>(ints);
    std::cout << "int after StandardbyAbs:\n" << ints;

    my_container<colourful_ball<double>> balls(0);
    balls.push_back(colourful_ball<double>(1.0, 1.0, 1.0, 2.5, RED));
    balls.push_back(colourful_ball<double>(1.0, 1.0, 1.0, 1.0, BLUE));
    balls.push_back(colourful_ball<double>(1.0, 1.0, 1.0, 2.5, GREEN));
    balls.push_back(colourful_ball<double>(1.0, 1.0, 1.0, 0.5, BLUE));
    balls.push_back(colourful_ball<double>(1.0, 1.0, 1.0, 1.0, RED));
    balls.push_back(colourful_ball<double>(1.0, 1.0, 1.0, 2.5, BLUE));
    balls.push_back(colourful_ball<double>(2.0, 2.0, 2.0, 2.5, RED));
    balls.push_back(colourful_ball<double>(2.0, 2.0, 2.0, 1.0, BLUE));

    std::cout << "\nballs before sort:\n" << balls;

    my_sort<my_container<colourful_ball<double>>, CmpByRadiusTieColour<colourful_ball<double>>>(balls);
    std::cout << "balls after CmpByRadiusTieColour:\n" << balls;

    my_sort<my_container<colourful_ball<double>>, CmpByColourTieRadius<colourful_ball<double>>>(balls);
    std::cout << "balls after CmpByColourTieRadius:\n" << balls;

    return 0;
}
