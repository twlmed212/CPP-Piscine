#include <stdexcept>
#include "Span.hpp"
#include <algorithm>
#include <iterator>

Span::Span(){
    // Default Constructor
}

Span::Span(int n) {
    _span.reserve(n);
}

Span::~Span(){
    //Destructor
}

Span::Span(const Span& other){
    (void) other;
    // Copy contrsutor
}

Span& Span::operator=(const Span& other){
    // Assign Operator
    if (this != &other){
        _span = other._span;
    }
    return *this;
}

const char* Span::OnlyPositiveNumbersAllowed::what() const throw() {
    return "Adding negative numbers is not allowed.";
}


const char* Span::NoSpaceException::what() const throw() {
    return "The vector is full, no space to add new elements.";
}
void Span::addNumber(int n){
    if (n < 0)
        throw OnlyPositiveNumbersAllowed();
    if (_span.size() < 100){
        _span.push_back(n);
        return;
    }
    throw NoSpaceException();
}

int Span::shortestSpan(){

    if (_span.size() < 2){
        throw std::runtime_error("Impossible to calculate shortest span without at least 2 elements.");
    }

    std::vector<unsigned int> tmp(_span);
    std::sort(tmp.begin(), tmp.end());

    unsigned int shortest = *(tmp.begin() + 1) - *tmp.begin();
    for(std::vector<unsigned int>::iterator current = tmp.begin() + 1;
            current != tmp.end(); ++current){
        if ((*(current + 1) - *(current)) < shortest){
            shortest = (*(current + 1) - *(current));
        }
    }
    return shortest;
}

int Span::longestSpan(){

    if (_span.size() < 2){
        throw std::runtime_error("Impossible to calculate longest span without at least 2 elements.");
    }
    int smallest = *std::min_element(_span.begin(), _span.end());
    int biggest = *std::max_element(_span.begin(), _span.end());
    return (biggest - smallest);
}