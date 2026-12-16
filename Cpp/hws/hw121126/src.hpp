
template <class T>
class Queue {
    struct Node {
        T value;
        Node* next;

        Node(const Node&) = delete;
        Node& operator=(const Node&) = delete;
        Node(Node&&) = delete;
        Node& operator=(Node&&) = delete;

        Node(const T&);
    };

    Queue(const Queue&);
    Queue& operator=(const Queue&);
    Queue(Queue&&);
    Queue& operator=(Queue&&);

    Node* head, *tail;

public:
    Queue();
    ~Queue();

    void pushBack(const T&);
    bool isEmpty() const;
    T extractFront();
    T& getFront(); 
    void clear();
};


template<class T>
class Queue<T*> {
    struct Node {
        T* value_ptr;
        Node* next;

        Node(const Node&) = delete;
        Node& operator=(const Node&) = delete;
        Node(Node&&) = delete;
        Node& operator=(Node&&) = delete;

        Node(T*);
    };

    Node* head, *tail;

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;
    Queue(Queue&&)= delete;
    Queue& operator=(Queue&&) = delete;

public:
    Queue();
    ~Queue();

    void pushBack(T*);
    bool isEmpty() const;
    T* extractFront();
    T* getFront(); 
    void clear();
};

// ----------------- Student ---------------

class Student {
    int id, age;
    char name[15];

public:
    Student(int, int, const char*);
    const char* getName() const;
    int getID() const;
    int getAge() const;
};


template<>
class Queue<Student> {
    struct Node {
        Student value;
        Node* next;

        Node(const Student&);

        Node(const Node&) = delete;
        Node& operator=(const Node&) = delete;
        Node(Node&&) = delete;
        Node& operator=(Node&&) = delete;
    };

    Queue(const Queue&);
    Queue& operator=(const Queue&);
    Queue(Queue&&);
    Queue& operator=(Queue&&);

    Node* head, *tail;

public:
    Queue();
    ~Queue();

    void pushBack(const Student&);
    bool isEmpty() const;
    Student extractFront();
    int getFront(); // return the first student id
    int getBack(); // return the last student id  
    void clear();

    Student* findById(int);
};


