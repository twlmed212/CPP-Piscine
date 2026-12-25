#include <stdexcept>
#include "Span.hpp"
#include <algorithm>
#include <iterator>

Span::Span() : _max(2){
    // Default Constructor
    _numbers.reserve(2);
}

Span::Span(unsigned int n) : _max(n){
    _numbers.reserve(n);
}

Span::~Span(){
    //Destructor
}

Span::Span(const Span& other){
    // Copy contrsutor
    if (this != &other){
        _max = other._max;
        _numbers = other._numbers;
    }
}

Span& Span::operator=(const Span& other){
    // Assign Operator
    if (this != &other){
        _max = other._max;
        _numbers = other._numbers;
    }
    return *this;
}

const char* Span::NoSpaceException::what() const throw() {
    return "Span is full, no space to add new elements.";
}

void Span::addNumber(int n){
   
    if (_numbers.size() >= _max)
        throw NoSpaceException();

    _numbers.push_back(n);
}

unsigned int Span::shortestSpan() const {

    if (_numbers.size() < 2){
        throw std::runtime_error("Impossible to calculate shortest span without at least 2 elements.");
    }
    std::vector<int> tmp(_numbers);
    std::sort(tmp.begin(), tmp.end());

    unsigned int shortest = 
                    static_cast<unsigned int>(*(tmp.begin() + 1))
                    - static_cast<unsigned int>(*tmp.begin());
    for(std::vector<int>::iterator current = tmp.begin() + 1;
            current != tmp.end(); ++current){
        unsigned int right = static_cast<unsigned int>(*current);
        unsigned int left = static_cast<unsigned int>(*(current - 1));
        if (right - left < shortest)
            shortest = right - left;
    }
    return shortest;
}

unsigned int Span::longestSpan() const{

    if (_numbers.size() < 2){
        throw std::runtime_error("Impossible to calculate longest span without at least 2 elements.");
    }
    int smallest = *std::min_element(_numbers.begin(), _numbers.end());
    int biggest = *std::max_element(_numbers.begin(), _numbers.end());
    return static_cast<unsigned int>(biggest) - static_cast<unsigned int>(smallest);
}