#include "bigint.hpp"
#include <sstream>
#include <cassert>

// static std::string s(const bigint &b)
// {
//     std::ostringstream o;
//     o << b;
//     return o.str();
// }



int main(void)
{
	const bigint a(42);
	bigint b(21), c, d(1337), e(d);

	// // base test
	std::cout << "a = " << a << std::endl;
	std::cout << "b = " << b << std::endl;
	std::cout << "c = " << c << std::endl;
	std::cout << "d = " << d << std::endl;
	std::cout << "e = " << e << std::endl;

	std::cout << "a + b = " << a + b << std::endl;
	std::cout << "a + c = " << a + c << std::endl;
	std::cout << "(c += a) = " << (c += a) << std::endl;
	std::cout << "c = " << c << std::endl;

	std::cout << "b = " << b << std::endl;
	std::cout << "++b = " << ++b << std::endl;
	std::cout << "b++ = " << b++ << std::endl;
	std::cout << "b = " << b << std::endl;

	// // b = 23, b << 10 -> 23000000000 + 42 = 23000000042
	std::cout << "(b << 10) + 42 = " << ((b << 10) + 42) << std::endl;
	std::cout << "(d <<= 4) = " << (d <<= 4) << ", d: " << d << std::endl;
	std::cout << "(d >>= 2) = " << (d >>= (const bigint)2) << ", d: " << d << std::endl;

	std::cout << "a = " << a << std::endl; // a = 42
	std::cout << "d = " << d << std::endl; // d = 5348
	std::cout << (d >>= (const bigint)10) << std::endl;;
	std::cout << (b >>= (const bigint)10) << std::endl;;
	std::cout << "(d) = " << (d) << std::endl; // (d < a) = 0
	std::cout << "(b) = " << (b) << std::endl; // (d < a) = 0
	std::cout << "(d < b) = " << (d < b) << std::endl; // (d < a) = 0
	std::cout << "(d > b) = " << (d > b) << std::endl; // (d > a) = 1
	// std::cout << "(d == d) = " << (d == d) << std::endl; // (d == d) = 1
	// std::cout << "(d != a) = " << (d != a) << std::endl; // (d != a) = 1
	// std::cout << "(d <= a) = " << (d <= a) << std::endl; // (d <= a) = 0
	// std::cout << "(d >= a) = " << (d >= a) << std::endl; // (d >= a) = 1

	// // extra
	// bigint x(12345678); bigint y(5);
	// std::cout << "(x << y) = " << (x << y) << ", x: " << x << ", y: " << y << std::endl;
	// std::cout << "(x >>= y) = " << (x >>= y) << ", x: " << x << ", y: " << y << std::endl;
	// std::cout << "(x >= y) = " << (x >= y) << ", x: " << x << ", y: " << y << std::endl;

	// std::cout << "x= " << (x <<= 5) << ", y= " << (y <<= 12) << std::endl;
	// std::cout << "(x >= y) = " << (x >= y) << ", x: " << x << ", y: " << y << std::endl;
    // assert(s(bigint(19) + bigint(1)) == "20");      // carry reset
    // assert(s(bigint(999) + bigint(1)) == "1000");   // last carry
    // assert(s(bigint(4294967295u) + bigint(4294967295u)) == "8589934590"); // past unsigned int
    // assert(!(bigint(42) > bigint(42)));            // > is strict
    // assert(bigint(42) >= bigint(42));
    // assert(bigint(9) < bigint(10));                // length first
    // assert(s(bigint(0) << 3) == "0");              // no leading zeros
    // assert(s(bigint(1337) >> 10) == "0");          // shift everything out
    // assert(s(bigint(1337) >> 2) == "13");
    // assert(s(bigint(42) << 3) == "42000");

    // bigint x;
    // for (int i = 0; i < 1000; i++)
    //     ++x;
    // assert(s(x) == "1000");
    // std::cout << "all bigint tests passed" << std::endl;
    return 0;
}