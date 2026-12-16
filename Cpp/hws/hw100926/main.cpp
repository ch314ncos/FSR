#include "src.hpp"
#include <iostream>

using namespace std;

int main() {

    // стресс тест 500к элементов
    MaxHeap stress_h;

    int N=500000;
    for (int i = 0; i < N; i++) {
        Priority p = (Priority)((i * 37 + 17) % 7);
        stress_h.insert(p, "test");
    }
    cout << "stress test finished\n" << endl;

    commands(stress_h);

    int size = stress_h.curLen();
    cout << "currlen before multi extractTop\n" << size << endl;

    for (int i=0; i < size; i++) {
        pair<Priority, str50> p = stress_h.extractTop();

        if (strcmp(p.second.getStr(), "test") != 0) {
            cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl; 
            cout << "Time when it was reached is " << i << endl;
        }  
    }

    cout << "\ncurrlen after multi extractTop "<< stress_h.curLen() << endl;

    commands(stress_h);

    // MaxHeap h;
    // cout << "1st time h" << endl;
    // commands(h);

    // // использование конструктора копирования
    // MaxHeap h2 = h;
    // // MaxHeap h2(h); 
    // cout << "1st time h2" << endl;
    // commands(h2);

    // int N=50000;
    // for (int i = 0; i < N; i++) {
    //     Priority p = (Priority)((i * 37 + 17) % 7);
    //     h2.insert(p, "test");
    // }
    // cout << "stress test finished\n" << endl;

    // cout << "h2 after insert" << endl;

    // commands(h2);

    // int size = h2.curLen();
    // cout << "currlen before multi extractTop\n" << size << endl;

    // for (int i=0; i < size; i++) {
    //     pair<Priority, str50> p = h2.extractTop();

    //     if (strcmp(p.second.getStr(), "test") != 0) {
    //         cout << "Top key: " << getKeyAsString(p.first) << " and value: " << p.second.getStr() << endl; 
    //         cout << "Time when it was reached is " << i << endl;
    //     }  
        
    // }

    // cout << "h2 after extractTop" << endl;

    // commands(h2);
    
    // cout << "h again" << endl;

    // commands(h);

    // использование конструктора перемещения
    // MaxHeap h3 = move(h); // move() перемещает объект в тип xvalue 
    // // MaxHeap h3(move(h));

    // commands(h3);

    // cout << "h after move constructor" << endl;

    // commands(h); // должна быть пустой

    return 0;
}
