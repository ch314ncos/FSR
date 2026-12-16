#include "src.hpp"
#include <iostream> 
#include <ctime>
#include <cstdlib>

int main() {
    std::srand(std::time(nullptr));

    Queue<Student> q;

    q.pushBack(Student(1, 19, "Vanya"));
    q.pushBack(Student(2, 20, "Alex"));
    q.pushBack(Student(3, 18, "Maria"));

    std::cout << "id Top: " << q.getFront() << '\n';

    Student* ptr = q.findById(2);

    if (ptr != nullptr)
        std::cout << "Found: " << ptr->getName() << '\n';

    Student s = q.extractFront();

    std::cout << "Extracted: " << s.getName() << '\n';
    std::cout << "id Top: " << q.getFront() << '\n';

    q.clear();

    std::cout << "Empty: " << q.isEmpty() << '\n';

    const char* names[5] = {"Ivan", "Kolya", "Tolik", "Alex", "Dima"};

    // нагрузочный тест 
    int N = 10000;
    for (int i=0; i < N; ++i) {
        q.pushBack(Student(1, 10, names[std::rand()/((RAND_MAX + 1u)/5)]));
    }

    q.pushBack(Student(99999, 1000, "Vova"));

    for (int i=0; i < N+1; ++i) {
        Student s = q.extractFront();

        if (i % 701 == 0) 
            std::cout << s.getName() << '\t';

        if (i % 1000 == 0)
            std::cout << s.getName() << '\t';
    }

    std::cout<< "\nEmpty: " << q.isEmpty();

    

    return 0;
}
