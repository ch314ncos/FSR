#include <cstddef>
#include <stdexcept>
#include <utility>
#include <iterator>

template <class T>
class Deque {
    struct Node {
        T value;
        Node* next, *prev;

        Node()
            : value{}, next(0), prev(0)
        {}
        explicit Node(const T& val)
            : value(val), next(0), prev(0)
        {}
        explicit Node(T&& val) 
            : value(std::move(val)), next(0), prev(0)
        {}

    private:
        Node(const Node&) = delete;
        Node& operator=(const Node&) = delete;
        Node(Node&&) = delete;
        Node& operator=(Node&&) = delete;
    };

    Node* head_, *tail_;
    int size_;

    // walks from the closer end (head_ or tail_) to reach index
    Node* node_at(int index) const {
        if (index < 0 || index >= size_) {
            throw std::out_of_range("Deque index out of range");
        }
        Node *cur = 0;
        if (index < size_ / 2) {
            cur = head_;
            for (int i = 0; i < index; ++i) {
                cur = cur->next;
            }
        } 
        else {
            cur = tail_;
            for (int i = size_ - 1; i > index; --i) {
                cur = cur->prev;
            }
        }

        return cur;
    }

public:
    class ConstIterator;

    class Iterator {
        friend class Deque;
        friend class ConstIterator;

        Node* node_;
        const Deque* owner_;

        Iterator(Node* node, const Deque* owner) 
            : node_(node), owner_(owner) 
        {}

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = T*;
        using reference = T&;

        Iterator()
            :node_(0), owner_(0)
        {}

        reference operator*() const { return node_->value; }
        pointer operator->() const { return &(node_->value); }

        Iterator& operator++() {
            if (node_) node_ = node_->next;
            return *this;
        }
        Iterator operator++(int) {
            Iterator tmp = *this;
            ++(*this);
            return tmp;
        }
        Iterator& operator--() {
            if (node_) {
                node_ = node_->prev;
            } 
            else if (owner_) { // if decrementing end() = {nullptr, this}
                node_ = owner_->tail_;
            }
            return *this;
        }
        Iterator operator--(int) {
            Iterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const Iterator& other) const {
            return node_ == other.node_ && owner_ == other.owner_;
        }
        bool operator!=(const Iterator& other) const {
            return !(*this == other);
        }
    };

    class ConstIterator {
        friend class Deque;

        const Node* node_;
        const Deque* owner_;

        ConstIterator(const Node* node, const Deque* owner)
            : node_(node), owner_(owner)
        {}

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using value_type = T;
        using difference_type = std::ptrdiff_t;
        using pointer = const T*;
        using reference = const T&;

        ConstIterator()
            : node_(nullptr), owner_(nullptr)
        {}
        ConstIterator(const Iterator& it)
            : node_(it.node_), owner_(it.owner_)
        {}

        reference operator*() const { return node_->value; }
        pointer operator->() const { return &(node_->value); }

        ConstIterator& operator++() {
            if (node_) node_ = node_->next;
            return *this;
        }
        ConstIterator operator++(int) {
            ConstIterator tmp = *this;
            ++(*this);
            return tmp;
        }
        ConstIterator& operator--() {
            if (node_) {
                node_ = node_->prev;
            }
            else if (owner_) { // if decrementing end() = {nullptr, this}
                node_ = owner_->tail_;
            }
            return *this;
        }
        ConstIterator operator--(int) {
            ConstIterator tmp = *this;
            --(*this);
            return tmp;
        }

        bool operator==(const ConstIterator& other) const {
            return node_ == other.node_ && owner_ == other.owner_;
        }
        bool operator!=(const ConstIterator& other) const {
            return !(*this == other);
        }
    };

    // Constructors / Destructor / Assignment
    Deque() 
        : head_(0), tail_(0), size_(0)
    {}

    Deque(int count, const T& value = T()) 
        : head_(nullptr), tail_(nullptr), size_(0)
    {
        for (int i = 0; i < count; ++i) {
            push_back(value);
        }
    }

    ~Deque() { clear(); }

    Deque(const Deque& other) 
        : head_(nullptr), tail_(nullptr), size_(0)
    {
        for (ConstIterator it = other.cbegin(); it != other.cend(); ++it) {
            push_back(*it);
        }
    }

    Deque(Deque&& other) 
        : head_(other.head_), tail_(other.tail_), size_(other.size_) {
        other.head_ = nullptr;
        other.tail_ = nullptr;
        other.size_ = 0;
    }

    Deque& operator=(const Deque& other) {
        if (this != &other) {
            Deque tmp(other);
            swap(tmp);
        }
        return *this;
    }

    Deque& operator=(Deque&& other) noexcept {
        if (this != &other) {
            clear();
            head_ = other.head_;
            tail_ = other.tail_;
            size_ = other.size_;
            other.head_ = nullptr;
            other.tail_ = nullptr;
            other.size_ = 0;
        }
        return *this;
    }

    // Element access
    T& operator[](int index) { return node_at(index)->value; }
    const T& operator[](int index) const { return node_at(index)->value; }

    T& front() {
        if (empty()) 
            throw std::out_of_range("Deque is empty");
        return head_->value;
    }
    const T& front() const {
        if (empty()) 
            throw std::out_of_range("Deque is empty");
        return head_->value;
    }

    T& back() {
        if (empty()) 
            throw std::out_of_range("Deque is empty");
        return tail_->value;
    }
    const T& back() const {
        if (empty()) 
            throw std::out_of_range("Deque is empty");
        return tail_->value;
    }

    // Iterators
    Iterator begin() noexcept { return Iterator(head_, this); }
    ConstIterator begin() const noexcept { return ConstIterator(head_, this); }
    ConstIterator cbegin() const noexcept { return ConstIterator(head_, this); }

    Iterator end() noexcept { return Iterator(nullptr, this); }
    ConstIterator end() const noexcept { return ConstIterator(nullptr, this); }
    ConstIterator cend() const noexcept { return ConstIterator(nullptr, this); }

    // Capacity
    bool empty() const noexcept { return size_ == 0; }
    int size() const noexcept { return size_; }

    // Modifiers
    void clear() noexcept {
        Node* cur = head_;
        while (cur) {
            Node* next = cur->next;
            delete cur;
            cur = next;
        }
        head_ = tail_ = nullptr;
        size_ = 0;
    }

    void push_back(const T& value) {
        Node* node = new Node(value);
        node->prev = tail_;
        if (tail_) {
            tail_->next = node;
        } 
        else {
            head_ = node;
        }
        tail_ = node;
        ++size_;
    }

    void push_back(T&& value) {
        Node* node = new Node(std::move(value));
        node->prev = tail_;
        if (tail_) {
            tail_->next = node;
        } else {
            head_ = node;
        }
        tail_ = node;
        ++size_;
    }

    void pop_back() {
        if (empty()) 
            throw std::out_of_range("Deque is empty");
        Node* old = tail_;
        tail_ = tail_->prev;
        if (tail_) {
            tail_->next = nullptr;
        } 
        else {
            head_ = nullptr;
        }
        delete old;
        --size_;
    }

    void push_front(const T& value) {
        Node* node = new Node(value);
        node->next = head_;
        if (head_) {
            head_->prev = node;
        } 
        else {
            tail_ = node;
        }
        head_ = node;
        ++size_;
    }

    void push_front(T&& value) {
        Node* node = new Node(std::move(value));
        node->next = head_;
        if (head_) {
            head_->prev = node;
        } 
        else {
            tail_ = node;
        }
        head_ = node;
        ++size_;
    }

    void pop_front() {
        if (empty()) 
            throw std::out_of_range("Deque is empty");
        Node* old = head_;
        head_ = head_->next;
        if (head_) {
            head_->prev = nullptr;
        } 
        else {
            tail_ = nullptr;
        }
        delete old;
        --size_;
    }

    Iterator insert(Iterator pos, const T& value) {
        if (pos.node_ == head_) {
            push_front(value);
            return begin();
        }
        if (pos.node_ == nullptr) {
            push_back(value);
            return Iterator(tail_, this);
        }
        Node* target = pos.node_;
        Node* node = new Node(value);
        node->next = target;
        node->prev = target->prev;
        target->prev->next = node;
        target->prev = node;
        ++size_;
        return Iterator(node, this);
    }

    Iterator insert(Iterator pos, T&& value) {
        if (pos.node_ == head_) {
            push_front(std::move(value));
            return begin();
        }
        if (pos.node_ == nullptr) {
            push_back(std::move(value));
            return Iterator(tail_, this);
        }
        Node* target = pos.node_;
        Node* node = new Node(std::move(value));
        node->next = target;
        node->prev = target->prev;
        target->prev->next = node;
        target->prev = node;
        ++size_;
        return Iterator(node, this);
    }

    Iterator insert(Iterator pos, int count, const T& value) {
        if (count <= 0) {
            return pos;
        }
        Iterator first_inserted = insert(pos, value);
        for (int i = 1; i < count; ++i) {
            insert(pos, value);
        }
        return first_inserted;
    }

    Iterator erase(Iterator pos) {
        if (!pos.node_) 
            throw std::out_of_range("Cannot erase end() iterator");
        Node* target = pos.node_;
        Node* next = target->next;

        if (target->prev) {
            target->prev->next = next;
        } 
        else {
            head_ = next;
        }
        if (next) {
            next->prev = target->prev;
        } 
        else {
            tail_ = target->prev;
        }

        delete target;
        --size_;
        return Iterator(next, this);
    }

    Iterator erase(Iterator first, Iterator last) {
        while (first != last) {
            first = erase(first);
        }
        return last;
    }

    void resize(int count) { resize(count, T()); }

    void resize(int count, const T& value) {
        if (count < 0) 
            throw std::out_of_range("Deque size cannot be negative");
        while (size_ > count) 
            pop_back();
        while (size_ < count) 
            push_back(value);
    }

    void swap(Deque& other) noexcept {
        std::swap(head_, other.head_);
        std::swap(tail_, other.tail_);
        std::swap(size_, other.size_);
    }
};

