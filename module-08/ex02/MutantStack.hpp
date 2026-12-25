#ifndef MUTANTSTACK_HPP
#define MUTANTSTACK_HPP

# include <stack>

template <typename T>
class MutantStack : public std::stack<T> {
    public:
        MutantStack();//default constracture
        ~MutantStack();// Destrcture
        MutantStack(const MutantStack& other);// copy constructure
        MutantStack& operator=(const MutantStack& other);// assign operator

        typedef typename std::stack<T>::container_type::iterator iterator;
        typedef typename std::stack<T>::container_type::const_iterator const_iterator;
        typedef typename std::stack<T>::container_type::reverse_iterator reverse_iterator;

        iterator begin();
        iterator end();

        const_iterator begin() const ;
        const_iterator end() const ;

        reverse_iterator rbegin();
        reverse_iterator rend();
};
#endif