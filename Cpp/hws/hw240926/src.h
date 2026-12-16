#pragma once
// файл src.h будет поделючен 1 раз во время компиляции

class Country {
    static double g; 
    static const double G;
    static const double R;

    long long population; 
    double rating; // рейтинг президента
    char name[20];


    public:
        Country(int p=1000000000, double r=60.0);

        static void setGravity(double grav);
        static double getGravity();

        void PlutoBomb(int n, Country& c_to, Country &c_from);

        void allowImmigrants();

        long long getPopulation() const;
        void setPopulation(long long p);

        double getRating() const;
        void setRating(double r);

};

void commands(Country &c_from, Country &c_to);

