#include <iostream>
#include <string>
#include <cmath>
#include <iomanip>

#include <fstream>

using std::ios;

double get_square(int a, int b, int c)
{
    double p = (a + b + c) / 2.0;
    return sqrt(p * (p - a) * (p - b) * (p - c));
}

int get_square(int a, int b)
{
    return a * b;
}

int main()
{
    int a, b, c;

    std::cin >> a >> b >> c;

    double s3 = get_square(a, b, c);

    std::cin >> a >> b;

    std::cout << std::format("", s3);

    return 0;
}