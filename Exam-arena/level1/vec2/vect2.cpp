#include "vect2.hpp"

vect2::vect2() : x(0), y(0){

}

vect2::vect2(int a, int b) : x(a), y(b){

}
vect2::vect2(const vect2& other) {
    *this = other;
}
vect2& vect2::operator=(const vect2& other){
    if (this != &other){
        x  = other.x;
        y = other.y;
    }
    return *this;
}
vect2::~vect2(){}
int vect2::getX() const {
    return x;
}

int vect2::getY() const {
    return y;
}

int vect2::operator[](int n) const {
    if (n == 0)
        return x;
    return y;
}

int& vect2::operator[](int n) {
    if (n == 0)
        return x;
    return y;
}
vect2 vect2::operator++(int){
    vect2 tmp(*this);
    this->x += 1;
    this->y += 1;
    return tmp;
}
vect2& vect2::operator++(){
    this->x += 1;
    this->y += 1;
    return (*this);
}

vect2 vect2::operator--(int){
    vect2 tmp(*this);
    this->x -= 1;
    this->y -= 1;
    return tmp;
}
vect2& vect2::operator--(){
    this->x -= 1;
    this->y -= 1;
    return (*this);
}

vect2& vect2::operator+=(const vect2& other) {
    this->x += other.x;
    this->y += other.y;
    return *this;
}
vect2& vect2::operator-=(const vect2& other) {
    this->x -= other.x;
    this->y -= other.y;
    return *this;
}
vect2& vect2::operator*=(const vect2& other) {
    this->x *= other.x;
    this->y *= other.y;
    return *this;
}


vect2& vect2::operator+=(int n) {
    this->x += n;
    this->y += n;
    return *this;
}
vect2& vect2::operator-=(int n) {
    this->x -= n;
    this->y -= n;
    return *this;
}
vect2& vect2::operator*=(int n) {
    this->x *= n;
    this->y *= n;
    return *this;
}

vect2 vect2::operator*(int n) const {
    return (vect2(this->x * n, this->y * n));
}
vect2 vect2::operator+(int n) const {
    return (vect2(this->x + n, this->y + n));
}
vect2 vect2::operator-(int n) const {
    return (vect2(this->x - n, this->y - n));
}

vect2 vect2::operator+(const vect2& other) const {
    return vect2(this->x + other.x, this->y + other.y);
}
vect2 vect2::operator-(const vect2& other) const {
    return vect2(this->x - other.x, this->y - other.y);
}
vect2 vect2::operator*(const vect2& other) const {
    return vect2(this->x * other.x, this->y * other.y);
}

vect2 vect2::operator-() {
    return vect2(-this->x, -this->y);
}

vect2 operator*(int n, const vect2& other){
    return vect2(other.getX() * n, other.getY() * n);
}
vect2 operator+(int n, const vect2& other){
    return vect2(other.getX() + n, other.getY() + n);
}
vect2 operator-(int n, const vect2& other){
    return vect2(other.getX() - n, other.getY() - n);
}


bool vect2::operator==(const vect2& other) const {
    if (this == &other)
        return true;
    return (this->x == other.x && this->y == other.y);
};
bool vect2::operator!=(const vect2& other) const {
    if (this == &other)
        return false;
    return (this->x != other.x || this->y != other.y);
};

std::ostream& operator<<(std::ostream& out, const vect2& other){
    out << "{" << other.getX() << ", " << other.getY() << "}";
    return out;
}