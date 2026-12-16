#include <iostream>
#include <fstream>
#include <cstdio>
#include "src.hpp"

using namespace std;

int main(int argc, char* argv[]) {
    try {
        if (argc != 3) 
            throw FileError("", "Must be 2 files while run");

        ifstream in(argv[1]);

        if (!in.is_open())
            throw FileError(argv[1], "Cannot open input file");

        ofstream out(argv[2]);

        if (!out.is_open())
            throw FileError(argv[2], "Cannot open output file");

        Laguerre lag;

        double x;
        int n;

        while (in >> x >> n) {
            try {
                out << lag.calc(x, n) << '\n';

                if (!out)
                    throw FileError("output.txt", "Cannot write to file");
            }
            catch (const InvalidArgument& e) {
                cerr << e.getMessage() << '\n';

                out << "NaN\n";
                if (!out)
                    throw FileError("output.txt", "Cannot write to file");
            }
        }

        if (!in.eof()) {
            out << "NaN\n";
            if (!out)
                throw FileError("output.txt", "Cannot write to file");

            throw FileError("input.txt", "Invalid input data format");
        }

        in.close();
        out.close();
    }
    catch (const FileError& e) {
        cerr << e.getMessage() << '\n';
        return 1;
    }
    catch (const bad_alloc& e) {
        cerr << "Memory allocation error: " << e.what() << '\n';
        return 1;
    }
    catch (...) {
        cerr << "Unknown error" << '\n';
        return 1;
    }

    return 0;
}