#include <iostream>
#include <string>
#include "whatever.hpp"

int main( void )
{
    std::cout << "----- Subject test -----" << std::endl;
    int a = 2;
    int b = 3;

    ::swap( a, b );
    std::cout << "a = " << a << ", b = " << b << std::endl;
    std::cout << "min( a, b ) = " << ::min( a, b ) << std::endl;
    std::cout << "max( a, b ) = " << ::max( a, b ) << std::endl;

    std::string c = "chaine1";
    std::string d = "chaine2";

    ::swap(c, d);
    std::cout << "c = " << c << ", d = " << d << std::endl;
    std::cout << "min( c, d ) = " << ::min( c, d ) << std::endl;
    std::cout << "max( c, d ) = " << ::max( c, d ) << std::endl;

    std::cout << std::endl << "----- Other types -----" << std::endl;
    double x = 4.2;
    double y = 2.4;
    std::cout << "min( x, y ) = " << ::min( x, y ) << std::endl;
    std::cout << "max( x, y ) = " << ::max( x, y ) << std::endl;

    char c1 = 'a';
    char c2 = 'z';
    ::swap(c1, c2);
    std::cout << "c1 = " << c1 << ", c2 = " << c2 << std::endl;

    std::cout << std::endl << "----- Equal values return the second one -----" << std::endl;
    int first = 5;
    int second = 5;
    std::cout << "min returns second: " << (&::min(first, second) == &second ? "yes" : "no") << std::endl;
    std::cout << "max returns second: " << (&::max(first, second) == &second ? "yes" : "no") << std::endl;

    return 0;
}
