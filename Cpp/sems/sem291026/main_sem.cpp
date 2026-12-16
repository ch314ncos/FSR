#include <iostream>
#include "sem.hpp"

using namespace std;

int main() {
    // SuperStar ss(4, 10, 3, 4);
    
    Star& bs = *new SuperStar(4, 10, 3, 4);

    cout << "image num of SuperStar using Star&\t" << bs.image_num() << endl; // 4
    cout << "image num of Star using from ptr SuperStar to Star&\t" << bs.Star::image_num() << endl; // 1

    SuperStar ss(4, 5, 3, 8);


    Star* bs_p = new SuperStar(3, 5, 3, 2);
    cout << "image num using Star*\t" << bs_p->image_num() << endl; // 2
   

    Body& bl = *new Star(1, 2);

    cout << "visual rad using reference\t" << bl.get_visual_rad() << endl;

    Body *b_p = new Planet(3, 2, 0);

    cout << "visual rad using poiter\t" << b_p->get_visual_rad() << endl;

    delete &bl;
    delete b_p;
    delete &bs;
    delete bs_p;

    return 0;
}