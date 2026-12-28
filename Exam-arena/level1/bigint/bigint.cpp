#include "bigint.hpp"

bigint::bigint() : _number("0"){
}

bigint::bigint(unsigned int n){
    std::ostringstream strm ; 
    strm << n;
    _number = strm.str();
}

bigint::bigint(const bigint& other) : _number(other._number){
}

bigint::~bigint(){
}

bigint& bigint::operator=(const bigint& other){
    if (this != &other){
        _number = other._number;
    }
    return *this;
}

std::string bigint::getNumber() const {
    return _number;
}
bigint& bigint::operator++(){
    std::string result;//1000
    int i = this->_number.size() - 1;//999
    int j = 0;
    int carry = 0;//1
    while (i >= 0 || j >= 0 || carry){//999 + 1
        int sum = carry;//10
        if (i >= 0)//0
            sum += this->_number[i--] - 48;//9
        if (j >= 0){
            sum += 1;//9+1=10
            j--;
        }
        result.insert(result.begin(), char(48 + (sum % 10)));
        carry = sum / 10;//1
    }
    this->_number = result;
    return *this;
}

bigint bigint::operator++(int){
    bigint temp(*this);
    std::string result;//1000
    int i = this->_number.size() - 1;//999
    int j = 0;
    int carry = 0;//1
    while (i >= 0 || j >= 0 || carry){//999 + 1
        int sum = carry;//10
        if (i >= 0)//0
            sum += this->_number[i--] - 48;//9
        if (j >= 0){
            sum += 1;//9+1=10
            j--;
        }
        result.insert(result.begin(), char(48 + (sum % 10)));
        carry = sum / 10;//1
    }
    this->_number = result;
    return temp;
}
bigint& bigint::operator+=(const bigint& other){
    std::string result;//1000
    int i = this->_number.size() - 1;//999
    int j = other._number.size() - 1;//1
    int carry = 0;//1
    while (i >= 0 || j >= 0 || carry){//999 + 1
        int sum = carry;//10
        if (i >= 0)//0
            sum += this->_number[i--] - 48;//9
        if (j >= 0)//0
            sum += other._number[j--] - 48;//9+1=10
        result.insert(result.begin(), char(48 + (sum % 10)));
        carry = sum / 10;//1
    }
    this->_number = result;
    return *this;
}
bigint bigint::operator+(const bigint& other) const {
    std::string result;
    int i = this->_number.size() - 1;
    int j = other._number.size() - 1;
    int carry = 0;
    while(i >= 0 || j >= 0 || carry){
        int sum = carry;
        if (i >= 0)
            sum += this->_number[i--] - 48;
        if (j >= 0)
            sum += other._number[j--] - 48;
        result.insert(result.begin(), char(48 + sum % 10));
        carry = sum / 10;
    }
    bigint v;
    v._number = result;
    return v;
}

bigint bigint::operator<<(unsigned int n) const {
    bigint v(*this);
    if (v._number != "0")
        v._number.append(n, '0');

    return v;
}
bigint bigint::operator>>(unsigned int n ) const {
    bigint v(*this);
    if (n >= v._number.size()){
        v._number = "0";
    }else{
        v._number.erase(v._number.size() - n);
    }
    return v;
}

bigint& bigint::operator>>=(unsigned int n) {
    *this = *this >> n;
    return *this;
}
bigint& bigint::operator<<=(unsigned int n) {
    *this = *this << n;
    return *this;
}

static unsigned int to_uint(const bigint& v){
    std::istringstream strm(v.getNumber());
    unsigned int result;
    strm >> result;
    return result;
}


bigint bigint::operator<<(const bigint& other) const {
    return (*this << to_uint(other));
}
bigint bigint::operator>>(const bigint& other) const {
    return (*this >> to_uint(other));
}

bigint& bigint::operator>>=(const bigint& other) {
    return (*this >>= to_uint(other));
}
bigint& bigint::operator<<=(const bigint& other) {
    return (*this <<= to_uint(other));
}
bool bigint::operator<(const bigint& other) const {
    if (_number.size() != other._number.size()){
        return _number.size() < other._number.size();
    }
    return _number < other._number;
}
bool bigint::operator>(const bigint& other) const {
    if (_number.size() != other._number.size()){
        return _number.size() > other._number.size();
    }
    return _number > other._number;
}
bool bigint::operator==(const bigint& other) const {
    return _number == other._number;
}
bool bigint::operator!=(const bigint& other) const {
    return _number != other._number;
}
bool bigint::operator<=(const bigint& other) const {
    if (_number.size() != other._number.size()){
        return _number.size() < other._number.size();
    }
    return _number <= other._number;
}
bool bigint::operator>=(const bigint& other) const {
    if (_number.size() != other._number.size()){
        return _number.size() > other._number.size();
    }
    return _number >= other._number;
}
std::ostream& operator<<(std::ostream& out, const bigint& other){
    out << other.getNumber();
    return out;
}
