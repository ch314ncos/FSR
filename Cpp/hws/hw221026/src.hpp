using namespace std;

class Error {
protected:
    char message[100];
public:
    Error(const char* );
    const char* getMessage() const;
};

class InvalidArgument : public Error {
public:
    InvalidArgument(int, const char*);
};

class FileError : public Error {
public:
    FileError(const char*, const char*);
};

class DynArray {
    double* array;
    int cpct, clen;
    void resizeArray();
public:
    explicit DynArray(unsigned int cpct=0); // значение по умолчанию тут или в src.cpp?
    DynArray(const DynArray&);
    DynArray& operator=(const DynArray&);
    double operator[](unsigned int ) const;
    bool has(unsigned int) const ;
    void insert(double);
    bool isEmpty() const ;
    int getClen() const;
    ~DynArray();
};

class Laguerre {
    struct Node {
        double x;
        Node* next;
        DynArray poly;
        Node(double);
        Node(const Node&) = delete;
        Node& operator=(const Node&) = delete;
        double calc(double, int);
        // ~Node(); не нужен, генерится автоматически и норм
    };
    Node* head, *tail;
    Laguerre(const Laguerre&) = delete;
    Laguerre& operator=(const Laguerre&) = delete;
public:
    explicit Laguerre();
    double calc(double, int);
    ~Laguerre();
};