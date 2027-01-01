#ifndef BIGINT_HPP
#define BIGINT_HPP

# include <iostream>

class bigint {
    private:
        std::string _number;
    public:
        bigint();
        bigint(unsigned int n);
        bigint(const bigint& other);
        bigint& operator=(const bigint& other);
        ~bigint();

        std::string getNumber() const;

        bigint operator+(const bigint& other) const;
        bigint operator+(int) const;

        bigint& operator+=(const bigint& other);
        bigint& operator++();// pre
        bigint operator++(int);// post

        bigint operator<<(unsigned int) const;
        bigint operator>>(unsigned int) const;
        bigint& operator<<=(unsigned int);
        bigint& operator>>=(unsigned int);

        bigint operator<<(const bigint& other) const;
        bigint operator>>(const bigint& other) const;
        bigint& operator<<=(const bigint& other);
        bigint& operator>>=(const bigint& other);

        bool operator<(const bigint& other) const;
        bool operator>(const bigint& other) const;
        bool operator==(const bigint& other) const;
        bool operator!=(const bigint& other) const;
        bool operator>=(const bigint& other) const;
        bool operator<=(const bigint& other) const;
};

std::ostream& operator<<(std::ostream& out, const bigint& other);

#endif