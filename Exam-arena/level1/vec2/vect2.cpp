#include "vect2.hpp"

vect2::vect2() : x(0), y(0){

}
vect2::vect2(int a, int b) : x(a), y(b){

}
vect2::vect2(const vect2& other) : x(other.x), y(other.y) {

}

vect2::~vect2(){

}
vect2& vect2::operator=(const vect2& other){
    if (this != &other){
        x = other.x;
        y = other.y;
    }
    return *this;
}

int vect2::getX() const {
    return x;
}

int vect2::getY() const {
    return y;
}

std::ostream& operator<<(std::ostream& out, vect2& other){
    out << "{" << other.getX() << ", " << other.getY() << "}";
    return out;
}



std::ostream& operator<<(std::ostream& out,const vect2& other){
    out << "{" << other.getX() << ", " << other.getY() << "}";
    return out;
}

int vect2::operator[](int i) const{
    if (i == 0)
        return x;
    return y;
}


int &vect2::operator[](int i){
    if (i == 0)
        return x;
    return y;
}

vect2& vect2::operator++(){
    x++;
    y++;
    return *this;
}

vect2 vect2::operator++(int){
    vect2 temp = *this;
    x++;
    y++;
    return temp;
}

vect2& vect2::operator--(){
    x--;
    y--;
    return *this;
}

vect2 vect2::operator--(int){
    vect2 temp = *this;
    x--;
    y--;
    return temp;
}

vect2& vect2::operator+=(const vect2& other){
    x += other.x;
    y += other.y;
    return *this;
}

vect2& vect2::operator-=(const vect2& other){
    x -= other.x;
    y -= other.y;
    return *this;
}

vect2 vect2::operator*(int n) const{
    return vect2(x * n, y * n);
}

vect2 vect2::operator+(const vect2& other) const {
    return vect2(x + other.x, y + other.y);
}

vect2 vect2::operator-(const vect2& other) const {
    return vect2(x - other.x, y - other.y);
}


vect2 operator*(int scalar, const vect2& vector)
{
    return vector * scalar;
}
vect2& vect2::operator*=(int n) {
    this->x = this->x * n;
    this->y = this->y * n;
    return *this;
}


vect2& vect2::operator-(){
    this->x = -this->x;
    this->y = -this->y;
    return *this;
}

bool vect2::operator==(const vect2& other){
    return (x == other.x && y == other.y);
}

bool vect2::operator!=(const vect2& other){
    return (x != other.x && y != other.y);
}