#include "vect2.hpp"

vect2::vect2() : a(0), b(0){

}
vect2::vect2(int i, int j) : a(i), b(j){

}
vect2::vect2(const vect2& other) : a(other.a), b(other.b){

}
vect2::~vect2(){

}
vect2& vect2::operator=(const vect2& other){
    if (this != &other){
        a = other.a;
        b = other.b;
    }
    return *this;
}

int vect2::operator[](unsigned int i) const {
    if (i  != 0)
        return b;
    return a;
}

int& vect2::operator[](unsigned int i)  {
    if (i  != 0)
        return b;
    return a;
}
vect2 vect2::operator++(int) {
    vect2 tmp(*this);
    this->a += 1;
    this->b += 1;
    return tmp;
}
vect2& vect2::operator++() {
    this->a += 1;
    this->b += 1;
    return *this;
}

vect2 vect2::operator--(int) {
    vect2 tmp(*this);
    this->a -= 1;
    this->b -= 1;
    return tmp;
}
vect2& vect2::operator--() {
    this->a -= 1;
    this->b -= 1;
    return *this;
}
vect2& vect2::operator+=(const vect2& other){
    this->a += other.a;
    this->b += other.b;
    return *this;
}
vect2& vect2::operator-=(const vect2& other){
    this->a -= other.a;
    this->b -= other.b;
    return *this;
}

vect2& vect2::operator*=(int n){
    this->a *= n;
    this->b *= n;
    return *this;
}
vect2 vect2::operator*(unsigned int n)  const{
    return vect2(a * n, b * n);
}

vect2 vect2::operator+(const vect2& other)  const{
    return vect2(a + other.a, b + other.b);
}
vect2 operator*(unsigned int n, const vect2& other){
    return vect2(other.getA() * n, other.getB() * n);
}
vect2 vect2::operator-(const vect2& other)  const{
    return vect2(a - other.a, b - other.b);
}

vect2 vect2::operator-()  const{
    return vect2(-a, -b);
}

bool vect2::operator==(const vect2& other) const {
    if (this == &other)
        return true;
    return (a == other.a && b == other.b);
}

bool vect2::operator!=(const vect2& other) const {
    if (this != &other)
        return true;
    return !(*this == other);
}
// Your function must be printable with the << operator such as:
//         std::cout << v << std::endl;
// produce the same output as:
//         std::cout << "{" << v[0] << ", " << v[1] << "}" << std::endl;
int vect2::getA() const{
    return a;
}
int vect2::getB() const{
    return b;
}
std::ostream& operator<<(std::ostream& out, const vect2& other){
    out << "{" << other.getA() <<", " << other.getB() << "}" << std::endl;
    return out;
}