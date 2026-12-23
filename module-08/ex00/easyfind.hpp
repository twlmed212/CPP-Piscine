#ifndef EASYFIND_HPP
#define EASYFIND_HPP

# include <algorithm>
# include <iostream>
# include <stdexcept>

class NotFoundException : public std::exception {
    public:
        virtual const char *what() const throw() {
            return "\e[1;31mThe value not found.\e[0m";
        }
};

template <typename T>
typename T::iterator easyfind(T &container, int value){
    typename T::iterator it = std::find(container.begin(), container.end(), value);
    if (it != container.end()){
       return it;
    }
    throw NotFoundException();
}

template <typename T>
typename T::const_iterator easyfind(const T &container, int value) {
    typename T::const_iterator it = std::find(container.begin(), container.end(), value);
    if (it != container.end()){
       return it;
    }
    throw NotFoundException();
}

#endif