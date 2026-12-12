#include <iostream>
#include <string>
#include <cctype>
#include "iter.hpp"

template <typename T>
void print(const T& x) {
    std::cout << x << " ";
}

void addOne(int& n) {
    n++;
}

void toUpper(std::string& s) {
    for (size_t i = 0; i < s.size(); i++)
        s[i] = std::toupper(static_cast<unsigned char>(s[i]));
}

int main()
{
    std::cout << "----- int array -----" << std::endl;
    int nums[] = {1, 2, 3, 4, 5};
    std::cout << "before: ";
    ::iter(nums, 5, print<int>);
    std::cout << std::endl;

    ::iter(nums, 5, addOne);
    std::cout << "after addOne: ";
    ::iter(nums, 5, print<int>);
    std::cout << std::endl;

    std::cout << std::endl << "----- string array -----" << std::endl;
    std::string words[] = {"hello", "from", "iter"};
    std::cout << "before: ";
    ::iter(words, 3, print<std::string>);
    std::cout << std::endl;

    ::iter(words, 3, toUpper);
    std::cout << "after toUpper: ";
    ::iter(words, 3, print<std::string>);
    std::cout << std::endl;

    std::cout << std::endl << "----- const double array -----" << std::endl;
    const double dbl[] = {1.5, 2.25, 3.75};
    ::iter(dbl, 3, print<double>);
    std::cout << std::endl;

    std::cout << std::endl << "----- NULL array -----" << std::endl;
    ::iter(static_cast<int*>(NULL), 3, addOne);
    std::cout << "nothing happens" << std::endl;

    return 0;
}
