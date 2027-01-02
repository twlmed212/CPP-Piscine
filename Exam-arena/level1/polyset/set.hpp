#ifndef SET_HPP
#define SET_HPP

# include "searchable_bag.hpp"

class set {
    private:
        searchable_bag& bag;
        set();
        set& operator=(const set& other);
    public:
        set(searchable_bag& bg);
        set(const set& other);
        ~set();

        void insert(int);
        void insert(int *, int);
        void print() const;
        void clear();
        bool has(int) const;

        searchable_bag& get_bag() const;
};

#endif