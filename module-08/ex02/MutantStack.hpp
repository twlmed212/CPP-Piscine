#ifndef MUTANTSTACK_HPP
#define MUTANTSTACK_HPP

# include <stack>

template <typename T>
class MutantStack : public std::stack<T> {
    public:
        MutantStack()// Default Constructor
        MutantStack(T sk);
        
        typedef typename std::stack<T>::container_type::iterator iterator;
        typedef typename std::stack<T>::container_type::const_iterator const_iterator;

        iterator begin(){
            return (this->c.begin());
        }
        iterator end(){
            return this->c.end();
        }

        const_iterator rbegin(){
            return this->c.rbegin();
        }
        const_iterator rend(){
            return this->c.rend();
        }
};
#endif