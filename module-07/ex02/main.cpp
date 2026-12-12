#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Array.hpp"

#define MAX_VAL 750

int main()
{
    srand(time(NULL));

    std::cout << "----- Empty array -----" << std::endl;
    Array<int> empty;
    std::cout << "size: " << empty.size() << std::endl;
    try {
        empty[0] = 1;
    } catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    std::cout << std::endl << "----- Default init -----" << std::endl;
    Array<int> zeros(5);
    for (unsigned int i = 0; i < zeros.size(); i++)
        std::cout << zeros[i] << " ";
    std::cout << std::endl;

    std::cout << std::endl << "----- Deep copy -----" << std::endl;
    Array<std::string> a(3);
    a[0] = "one";
    a[1] = "two";
    a[2] = "three";

    Array<std::string> b(a);
    Array<std::string> c;
    c = a;

    a[0] = "changed";
    b[1] = "changed too";
    std::cout << "a: " << a[0] << ", " << a[1] << ", " << a[2] << std::endl;
    std::cout << "b: " << b[0] << ", " << b[1] << ", " << b[2] << std::endl;
    std::cout << "c: " << c[0] << ", " << c[1] << ", " << c[2] << std::endl;

    std::cout << std::endl << "----- Const array -----" << std::endl;
    const Array<std::string> constArr(a);
    std::cout << "constArr[2]: " << constArr[2] << ", size: " << constArr.size() << std::endl;

    std::cout << std::endl << "----- Out of bounds -----" << std::endl;
    try {
        std::cout << constArr[3] << std::endl;
    } catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }
    try {
        zeros[-1] = 0;
    } catch (const std::exception& e) {
        std::cout << "Exception: " << e.what() << std::endl;
    }

    std::cout << std::endl << "----- Big random test -----" << std::endl;
    Array<int> numbers(MAX_VAL);
    int* mirror = new int[MAX_VAL];
    for (int i = 0; i < MAX_VAL; i++) {
        const int value = rand();
        numbers[i] = value;
        mirror[i] = value;
    }
    {
        Array<int> tmp = numbers;
        Array<int> test(tmp);
    }

    bool same = true;
    for (int i = 0; i < MAX_VAL; i++) {
        if (mirror[i] != numbers[i]) {
            same = false;
            break ;
        }
    }
    if (same)
        std::cout << "values match" << std::endl;
    else
        std::cout << "didn't save the same value!!" << std::endl;
    delete[] mirror;

    return 0;
}
