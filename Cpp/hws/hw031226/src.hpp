template <class T>
class Deque {
    struct Node {
        T value;
        Node* next, *prev;

        Node();
        Node(T);
        Node(const Node&);
        Node& operator=(const Node&);
        Node(Node&&);
        Node& operator=(Node&&);
    };

    Node* head, *tail;
    int size, max_size;

public:
    class Iterator {};

    Deque();
    // Deque(); // with params 
    ~Deque();
    Deque(const Deque&);
    Deque(Deque&&);
    Deque& operator=(const Deque&);
    Deque& operator=(Deque&&);
    // assign?

    // elem access
    T& operator[](int); // with boundaries checking, so no at()
    const T& operator[](int) const;
    T& front();
    const T& front() const;
    T& back();
    const T& back() const;

    // iterators 




};
