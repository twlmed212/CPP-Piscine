#include "set.hpp"

set::set(searchable_bag& bg) : bag(bg){

}
set::set(const set& other) : bag(other.bag){
}
set::~set(){}

bool set::has(int value) const{
    return bag.has(value);
}
void set::insert(int value) {
    if (!has(value))
        bag.insert(value);
}
void set::insert(int *arr, int count){
    for (int i = 0; i < count; i++){
        insert(arr[i]);
    }
}
void set::print() const{
    bag.print();
}
void set::clear(){
    bag.clear();
}

searchable_bag& set::get_bag() const {
    return bag;
}