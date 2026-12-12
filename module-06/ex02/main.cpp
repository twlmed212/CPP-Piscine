#include <iostream>
#include <cstdlib>
#include <ctime>
#include "A.hpp"
#include "B.hpp"
#include "C.hpp"
 
Base* generate(void) {
    int choise = rand() % 3;

    if (choise == 0) {
        std::cout << "Generated: A" << std::endl;
        return new A();
    }
    else if (choise == 1) {
        std::cout << "Generated: B" << std::endl;
        return new B();
    }
    std::cout << "Generated: C" << std::endl;
    return new C();
}

void identify(Base* p) {
    if (dynamic_cast<A*>(p))
        std::cout << "A" << std::endl;
    else if (dynamic_cast<B*>(p))
        std::cout << "B" << std::endl;
    else if (dynamic_cast<C*>(p))
        std::cout << "C" << std::endl;
    else
        std::cout << "Unknow type" << std::endl;
}

void identify(Base& p) {
    try {
        A& a = dynamic_cast<A&>(p);
        (void)a;
        std::cout << "A" << std::endl;
        return ;
    } catch (const std::exception& e) {
    }

    try {
        B& b = dynamic_cast<B&>(p);
        (void)b;
        std::cout << "B" << std::endl;
        return ;
    } catch (const std::exception& e) {
    }

    try {
        C& c = dynamic_cast<C&>(p);
        (void)c;
        std::cout << "C" << std::endl;
        return ;
    } catch (const std::exception& e) {
    }
    std::cout << "Unknow type" << std::endl;
}

int main()
{
    srand(time(NULL));

    for (int i = 0; i < 5; i++) {
        std::cout << std::endl << "----- Test " << i + 1 << " -----" << std::endl;
        Base* ptr = generate();

        std::cout << "Identify by pointer: ";
        identify(ptr);
        std::cout << "Identify by refrence: ";
        identify(*ptr);

        delete ptr;
    }

    std::cout << std::endl << "----- NULL pointer -----" << std::endl;
    Base* empty = NULL;
    std::cout << "Identify by pointer: ";
    identify(empty);

    std::cout << std::endl << "----- Base object only -----" << std::endl;
    Base base;
    std::cout << "Identify by refrence: ";
    identify(base);

    return 0;
}
