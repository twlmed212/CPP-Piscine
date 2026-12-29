#ifndef BIGINT_HPP
#define BIGINT_HPP

# include <string>
# include <iostream>

class bigint {

    private:
        std::string _number;
    public:
        bigint();//default;
        // parametrized
        bigint(unsigned int n);
        //copy
        bigint(const bigint& other);
        //destructure
        ~bigint();
        // assigmen operator
        bigint& operator=(const bigint& other);
        std::string getNumber() const;
        
        bigint operator+(const bigint& other) const;
        bigint& operator+=(const bigint& other);

        bigint& operator++();
        bigint operator++(int);

        bigint operator<<(unsigned int n) const;
        bigint& operator<<=(unsigned int n);
        bigint& operator>>=(const bigint& other);

        bool operator<(const bigint& other) const;
        bool operator>(const bigint& other) const;
};

std::ostream& operator<<(std::ostream& out, const bigint& big);
#endif