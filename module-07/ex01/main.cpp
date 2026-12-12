#include "iter.hpp"
#include <iostream>
#include <cctype>
#include <string>

template <typename T>
void print(const T& x){
    std::cout << x << " ";
}

void addOne(int& n){
    n++;
}

void toUpper(std::string& s){
    for (size_t i = 0; i < s.size(); i++)
        s[i] = std::toupper(s[i]);
}

int main(){
    int nums[] = {1, 2, 3, 4, 5};
    std::cout << "ints: ";
    ::iter(nums, 5, print<int>);
    std::cout << std::endl;

    ::iter(nums, 5, addOne);
    std::cout << "after addOne: ";
    ::iter(nums, 5, print<int>);
    std::cout << std::endl;

    std::string words[] = {"hello", "from", "iter"};
    ::iter(words, 3, toUpper);
    std::cout << "strings: ";
    ::iter(words, 3, print<std::string>);
    std::cout << std::endl;

    const double dbl[] = {1.5, 2.25, 3.75};
    std::cout << "const doubles: ";
    ::iter(dbl, 3, print<double>);
    std::cout << std::endl;

    // ::iter(dbl, 3, addOne); // won't compile, array is const

    ::iter(static_cast<int*>(NULL), 3, addOne);
    std::cout << "NULL array ok" << std::endl;
    return 0;
}
