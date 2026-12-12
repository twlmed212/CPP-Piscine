#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Array.hpp"

#define MAX_VAL 750

int main(){
    std::cout << "--- empty array ---" << std::endl;
    Array<int> empty;
    std::cout << "size: " << empty.size() << std::endl;
    try {
        empty[0] = 1;
    } catch (const std::exception& e){
        std::cout << "error: " << e.what() << std::endl;
    }

    std::cout << "\n--- default init ---" << std::endl;
    Array<int> zeros(5);
    for (unsigned int i = 0; i < zeros.size(); i++)
        std::cout << zeros[i] << " ";
    std::cout << std::endl;

    std::cout << "\n--- deep copy ---" << std::endl;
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

    std::cout << "\n--- const access ---" << std::endl;
    const Array<std::string> constArr(a);
    std::cout << "constArr[2]: " << constArr[2] << " size: " << constArr.size() << std::endl;

    std::cout << "\n--- out of bounds ---" << std::endl;
    try {
        std::cout << constArr[3] << std::endl;
    } catch (const std::exception& e){
        std::cout << "error: " << e.what() << std::endl;
    }
    try {
        zeros[-1] = 0;
    } catch (const std::exception& e){
        std::cout << "error: " << e.what() << std::endl;
    }

    std::cout << "\n--- big random test ---" << std::endl;
    Array<int> numbers(MAX_VAL);
    int* mirror = new int[MAX_VAL];
    srand(time(NULL));
    for (int i = 0; i < MAX_VAL; i++){
        const int value = rand();
        numbers[i] = value;
        mirror[i] = value;
    }
    {
        Array<int> tmp = numbers;
        Array<int> test(tmp);
    }
    bool ok = true;
    for (int i = 0; i < MAX_VAL; i++){
        if (mirror[i] != numbers[i]){
            ok = false;
            break ;
        }
    }
    std::cout << (ok ? "values match" : "didn't save the same value!!") << std::endl;
    delete[] mirror;
    return 0;
}
