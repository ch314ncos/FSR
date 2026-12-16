/*Описать несколько классов (можно с не слишком сложной, но осмысленной семантикой), 
для каждого из которых будут перегружены 3 стандартных бинарных операции, 
одна унарная, операции ввода-вывода, а также описаны как минимум два конструктора 
и две операции преобразования.*/


#include <iostream>
#include "src.hpp"

int main() {
    try {
        Vehicle car1(190, 2, 0, 3, 2, 2), car2;
        cin >> car2;

        Garage g1;

        car1 + car2;
        car1 + g1;

        cout << g1;

        // cout << car2 << endl;
        
        // car2 = car1;

        
        // cout << car2 << endl;


        // cout << (car1 == car2) << endl;
        // cout << (car1 < car2) << endl;
        // cout << (car1 > car2) << endl;

    
        // ++car1;
        // cout << car1 << endl;
        // car1--;
        // cout << car1 << endl;
        
        // car1 + car2;

        // cout << double(car1) << endl;
        // cout << char(car2) << endl;

        // cout << car2.getHP() << '/' << car2.getStage() << '/' << car2.isDamaged() << '/' << car2.getLength() 
        //     << '/' << car2.getWidth() << '/' << car2.getHeight() << endl;  


        
        // Garage g1, g2;

       
        // g1 + car1;
        // cout << g1 << endl;
        // g1 + car2;
        // cout << g1 << endl;

        // cout << g1.getFreeVolume() << endl;

        // cout << double(g1) << ' ' << int(g1) << endl;

        // cout << g1[0] << endl;

        // cin >> g2;

        // cout << (g2 + car1 + car2);

        // cout << (g2 - car1);

        // cout << g2 / car1;

        


    }
    catch(Error& er) {
        er.getMessage();
    }






    


    return 0;
}