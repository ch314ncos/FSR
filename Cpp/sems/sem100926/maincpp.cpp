#include <iostream>

using namespace std;

#include <stdio.h>
#include <math.h>

// struct  Complex {
//    double x, y; 
// };

// double modulo(Complex c) {
//     return sqrt(modulo(c));
// }

// double modulo_z(Complex c) {
//     return c.x*c.x + c.y*c.y; 
// }

// Complex plus(Complex a, Complex b) {
//     Complex c = {a.x + b.x, a.y + b.y};

//     return c;
// }

// Complex mult(Complex a, Complex b) {
//     Complex c;
//     c.x = a.x*b.x - a.y*b.y;
//     c.y = a.x*b.y + a.y*b.x;

//     return c;
// }


struct  Complex {
    private:
        double x, y, phi, rho; 

        double modulo_2() {
            return x*x + y*y; 
        }

    public:
        Complex(double x1=0.0, double y1=0.0) {
            x = x1; y=y1; phi=atan2(y,x); rho=sqrt(x*x+y*y);
        }
        
        // void init(double r, double i) {x=r; y=i;}

        void set_x(double r) {x=r;}
        void set_y(double i) {y=i;}

        double get_x() {return x;}
        double get_y() {return y;}


        double modulo(/*Complex this*/) {
            return sqrt(modulo());
        }

        Complex plus(Complex &b) {
            Complex c;
            c.x = this->x + b.x;
            c.y = this->y + b.y;

            return c;
        }

        Complex mult(Complex b) {
            Complex c;
            c.x = this->x*b.x - this->y*b.y;
            c.y = this->x*b.y + this->y*b.x;

            return c;
        }

        double get_ang(Complex a) {
            return atan2(a.y, a.x);
        }
};

// struct  Complex {
//     private:
//         double phi, rho; 

//         double modulo_2() {
//             return rho*rho; 
//         }

//     public:
//         void init(double r, double i) {x=r; y=i;}

//         void set_x(double r) {x=r;}
//         void set_y(double i) {y=i;}

//         double get_x() {return x;}
//         double get_y() {return y;}


//         double modulo(/*Complex this*/) {
//             return sqrt(modulo());
//         }

//         Complex plus(Complex &b) {
//             Complex c;
//             c.x = this->x + b.x;
//             c.y = this->y + b.y;

//             return c;
//         }

//         Complex mult(Complex &b) {
//             Complex c;
//             c.x = this->x*b.x - this->y*b.y;
//             c.y = this->x*b.y + this->y*b.x;

//             return c;
//         }

//         double get_ang(Complex a) {
//             return atan2(a.y, a.x);
//         }
// };
// корче везде сделать через phi и rho
// идеал хранить 4, и не трахать голову - четко сказано братишка



int main() {
    // Complex a, b;
    // a.init(1.0, 0);
    // b.set_x(10);
    // b.set_y(3);

    // cout << modulo(a) << endl;

    // Complex c = plus(a, b);

    // cout << a.modulo() << endl;

    Complex a, b(1.0), c(1.1, -1.5);
    b = c + Complex();

    c.plus(6.0);
    



    return 0;
}

