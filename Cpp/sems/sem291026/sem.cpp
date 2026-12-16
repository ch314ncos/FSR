#include "sem.hpp"
#include <iostream>

Body::Body(double r, double m): radius(r), mass(m) {}

double Body::get_rad() const { return radius; }
double Body::get_mass() const { return mass; }
void Body::set_rad(double r) { radius = r; }
void Body::set_mass(double m) { mass = m; }


Star::Star(double r, double m, double l)
    : Body(r, m), luminosity(l) 
{}

double Star::get_visual_rad() const {
    return radius * 2.5 * luminosity;
}

int Star::image_num() const {
    return 1;
}

SuperStar::SuperStar(double r, double m, double l, int i)
    : Star(r, m, l), images(i)
{}

int SuperStar::image_num() const {
    return images;
}

Planet::Planet(double r, double m, bool ih)
    : Body(r, m), inhabited(ih)
{}

double Planet::get_visual_rad() const {
    return radius;
}

bool Planet::is_inhabited() const {
    return inhabited;
} 



