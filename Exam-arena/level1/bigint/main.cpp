#include "bigint.hpp"
#include <sstream>
#include <iostream>
#include <cassert>

static std::string s(const bigint &b)
{
    std::ostringstream o;
    o << b;
    return o.str();
}

int main()
{
    assert(s(bigint(19) + bigint(1)) == "20");      // carry reset
    assert(s(bigint(999) + bigint(1)) == "1000");   // last carry
    assert(s(bigint(4294967295u) + bigint(4294967295u)) == "8589934590"); // past unsigned int
    assert(!(bigint(42) > bigint(42)));            // > is strict
    assert(bigint(42) >= bigint(42));
    assert(bigint(9) < bigint(10));                // length first
    assert(s(bigint(0) << 3) == "0");              // no leading zeros
    assert(s(bigint(1337) >> 10) == "0");          // shift everything out
    assert(s(bigint(1337) >> 2) == "13");
    assert(s(bigint(42) << 3) == "42000");

    bigint x;
    for (int i = 0; i < 1000; i++)
        ++x;
    assert(s(x) == "1000");
    std::cout << "all bigint tests passed" << std::endl;
}