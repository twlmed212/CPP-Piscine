#include "bigint.hpp"
#include "sstream"

bigint::bigint(){
    _number = "0";    
}
bigint::bigint(unsigned int n) {
    std::ostringstream strm;
    strm << n;
    _number = strm.str();
}
bigint::bigint(const bigint& other){
    *this = other;
}
bigint& bigint::operator=(const bigint& other){
    if (this != &other){
        this->_number = other._number;
    }
    return *this;
}
bigint::~bigint(){
}

std::string bigint::getNumber() const{
    return _number;
}


bigint bigint::operator+(const bigint& other) const {
    std::string result;
    int carry = 0;
    int i = this->_number.size() - 1;
    int j = other._number.size() - 1;
    while (i >= 0 || j >= 0 || carry){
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

std::string to_str(int n) {
    std::ostringstream strm;
    strm << n;
    return strm.str();
}

bigint bigint::operator+(int n) const {
    std::string result;
    int carry = 0;
    int i = this->_number.size() - 1;
    std::string other = to_str(n);
    int j = other.size() - 1;
    while (i >= 0 || j >= 0 || carry){
        int sum = carry;
        if (i >= 0)
            sum += this->_number[i--] - 48;
        if (j >= 0)
            sum += other[j--] - 48;
        result.insert(result.begin(), char(48 + sum % 10));
        carry = sum / 10;
    }
    bigint v;
    v._number = result;
    return v;
}

bigint& bigint::operator+=(const bigint& other) {
    std::string result;
    int carry = 0;
    int i = this->_number.size() - 1;
    int j = other._number.size() - 1;
    while (i >= 0 || j >= 0 || carry){
        int sum = carry;
        if (i >= 0)
            sum += this->_number[i--] - 48;
        if (j >= 0)
            sum += other._number[j--] - 48;
        result.insert(result.begin(), char(48 + sum % 10));
        carry = sum / 10;
    }
    this->_number = result;
    return *this;
}

bigint& bigint::operator++() {
    std::string result;
    int carry = 0;
    int i = this->_number.size() - 1;
    int j = 0;
    while (i >= 0 || j >= 0 || carry){
        int sum = carry;
        if (i >= 0)
            sum += this->_number[i--] - 48;
        if (j >= 0){
            sum += 1;
            j--;
        }
        result.insert(result.begin(), char(48 + sum % 10));
        carry = sum / 10;
    }
    this->_number = result;
    return *this;
}

bigint bigint::operator++(int) {
    std::string result;
    int carry = 0;
    int i = this->_number.size() - 1;
    int j = 0;
    while (i >= 0 || j >= 0 || carry){
        int sum = carry;
        if (i >= 0)
            sum += this->_number[i--] - 48;
        if (j >= 0){
            sum += 1;
            j--;
        }
        result.insert(result.begin(), char(48 + sum % 10));
        carry = sum / 10;
    }
    bigint tmp = *this;
    this->_number = result;
    return tmp;
}

bigint bigint::operator<<(unsigned int n) const{
    bigint tmp(*this);
    if (tmp._number != "0"){
        tmp._number.append(n, '0');
    }
    return tmp;
}

bigint bigint::operator>>(unsigned int n) const{
    bigint tmp(*this);
    if (n >= tmp._number.size())
        return bigint(0);
    if (tmp._number != "0"){
        tmp._number.erase(tmp._number.size() - n);
    }
    return tmp;
}
bigint& bigint::operator<<=(unsigned int n){
    if (this->_number != "0"){
        this->_number.append(n, '0');
    }
    return *this;
}
bigint& bigint::operator>>=(unsigned int n){
    if (n >= this->_number.size()){
        this->_number = "0";
        return *this;
    }
    if (this->_number != "0"){
        this->_number.erase(this->_number.size() - n);
    }
    return *this;
}

unsigned int to_int(const bigint& other){
    std::istringstream strm(other.getNumber());
    unsigned int res = 0;
    strm >> res;
    return res;
}


bigint bigint::operator<<(const bigint& other) const{
    bigint tmp(*this);
    if (tmp._number != "0"){
        tmp._number.append(to_int(other), '0');
    }
    return tmp;
}

bigint bigint::operator>>(const bigint& other) const{
    unsigned int other_size = to_int(other);
    bigint tmp(*this);
    if (other_size >= this->_number.size()){
        return bigint(0);
    }
    if (tmp._number != "0"){
        tmp._number.erase(tmp._number.size() - other_size);
    }
    return tmp;
}
bigint& bigint::operator<<=(const bigint& other){
    if (this->_number != "0"){
        this->_number.append(to_int(other), '0');
    }
    return *this;
}
bigint& bigint::operator>>=(const bigint& other){
    unsigned int other_size =  to_int(other);
    if (other_size >= other._number.size()){
        this->_number = "0";
        return *this;
    }
    if (this->_number != "0"){
        this->_number.erase(this->_number.size() - other_size);
    }
    return *this;
}


bool bigint::operator<(const bigint& other){
    if (this->_number.size() != other._number.size()){
        return this->_number.size() < other._number.size();
    }
    return (this->_number < other._number);
}
bool bigint::operator>(const bigint& other){
    if (this->_number.size() != other._number.size()){
        return this->_number.size() > other._number.size();
    }
    return (this->_number > other._number);
}
bool bigint::operator==(const bigint& other){
    if (this != &other){
        return other._number == this->_number;
    }
    return true;
}
bool bigint::operator!=(const bigint& other){
    return !(*this == other);
}
bool bigint::operator>=(const bigint& other){
    if (this->_number.size() != other._number.size()){
        return this->_number.size() >= other._number.size();
    }
    return (this->_number >= other._number);
}
bool bigint::operator<=(const bigint& other){
    return !(this->_number >= other._number);
}

std::ostream& operator<<(std::ostream& out, const bigint& other){
    out << other.getNumber();
    return out;
}
