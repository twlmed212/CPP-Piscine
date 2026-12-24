#ifndef SPAN_HPP
#define SPAN_HPP

# include <vector>
# include <stdexcept>

class Span {
    private:
        std::size_t maxSize;
        std::vector<int> _span;
    public:
        Span();// default constructure
        Span(int n);// parametrized constructure
        ~Span();// Destructure
        Span(const Span& other);// Copy Constructure
        Span& operator=(const Span& other);// assign operatior

        void addNumber(int n);
        int shortestSpan();
        int longestSpan();

        class NoSpaceException : public std::exception {
            const char* what() const throw();
        };
};

#endif