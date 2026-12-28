#ifndef BIGINT_HPP
#define BIGINT_HPP

# include <string>
# include <sstream>

class bigint {
    private:
        std::string _number;
    public:
        bigint();// default
        bigint(unsigned int n);// parametrized
        bigint(const bigint& other);//copy
        bigint& operator=(const bigint& other);// assigment operator
        ~bigint();
        std::string getNumber() const;
        bigint operator+(const bigint& other) const;
        bigint& operator+=(const bigint& other);
        bigint& operator++();
        bigint operator++(int);
};

std::ostream& operator<<(std::ostream& out, const bigint& other);
#endif