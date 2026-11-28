
#include <iostream>
#include <cmath>
using namespace std;

class HashFunctions
{
    int tableSize;

public:

    HashFunctions(int size)
    {
        tableSize = size;
    }

    // 1. Division Method
    int divisionMethod(int key)
    {
        return key % tableSize;
    }

    // 2. Multiplication Method
    int multiplicationMethod(int key)
    {
        double A = 0.618;

        double value = key * A;

        double fraction = value - floor(value);

        return floor(tableSize * fraction);
    }

    // 3. Mid-Square Method
    // This example extracts middle two digits
    // for a four-digit squared key.
    int midSquareMethod(int key)
    {
        int square = key * key;

        int middleDigits = (square / 10) % 100;

        return middleDigits % tableSize;
    }

    // 4. Folding Method
    // This example uses groups of three digits.
    int foldingMethod(int key)
    {
        int part1 = key / 1000000;
        int part2 = (key / 1000) % 1000;
        int part3 = key % 1000;

        int sum = part1 + part2 + part3;

        return sum % tableSize;
    }
};

int main()
{
    HashFunctions h1(10);

    cout << "Division: "
         << h1.divisionMethod(123) << endl;

    cout << "Multiplication: "
         << h1.multiplicationMethod(25) << endl;

    HashFunctions h2(100);

    cout << "Mid-Square: "
         << h2.midSquareMethod(44) << endl;

    HashFunctions h3(1000);

    cout << "Folding: "
         << h3.foldingMethod(123456789) << endl;

    return 0;
}
