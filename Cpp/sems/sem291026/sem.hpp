#include <iostream>

class Body {
protected:
    double radius, mass;

public:
    Body(double r, double m); 

    virtual double get_visual_rad() const = 0; // чисто виртуальная функция
    double get_rad() const;
    double get_mass() const;
    void set_rad(double);
    void set_mass(double);

    virtual ~Body() {};
};

class Star : public Body {
protected:
    double luminosity;

public:
    Star(double r, double m, double l = 1);

    double get_visual_rad() const override;
    virtual int image_num() const;

    virtual ~Star() {};
};

class SuperStar : public Star {
    int images;

public:
    SuperStar(double r, double m, double l, int i);

    int image_num() const override; 

    virtual ~SuperStar() {};
};

class Planet : public Body {
    bool inhabited;

public:
    Planet(double r, double m, bool ih);

    virtual double get_visual_rad() const;
    bool is_inhabited() const;

    virtual ~Planet() {};
};