#ifndef SPAN_HPP
#define SPAN_HPP

# include <vector>
# include <iterator>
# include <stdexcept>


class Span {
    private:
        std::size_t _max;
        std::vector<int> _numbers;
    public:
        Span();// default constructure
        Span(unsigned int n);// parametrized constructure
        ~Span();// Destructure
        Span(const Span& other);// Copy Constructure
        Span& operator=(const Span& other);// assign operatior

        void addNumber(int n);
        unsigned int shortestSpan() const;
        unsigned int longestSpan() const;

        class NoSpaceException : public std::exception {
            public:
                const char* what() const throw();
        };

        template <typename It>
        void addRange(It first, It second);
};

#include "Span.tpp"

#endif
