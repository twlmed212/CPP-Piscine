#include "bigint.hpp"
#include <sstream>

bigint::bigint() : _number("0"){
}
bigint::bigint(unsigned int n) {
    std::ostringstream str;
    str << n;
    _number = str.str();
}
bigint::bigint(const bigint& other) : _number(other._number) {
    // copy constructure
}
bigint::~bigint(){
    // destrucutre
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

bigint bigint::operator+(const bigint& other) const {

    std::string result;
    int i = this->_number.size() - 1;
    int j = other._number.size() - 1;
    int carry = 0;
    while(i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0)
            sum += this->_number[i--] - 48;
        if (j >= 0)
            sum += other._number[j--] - 48;
        result.insert(result.begin(), char(48 + (sum % 10)));
        carry = sum / 10;
    }
    bigint v;
    v._number = result;
    return v;
}


bigint& bigint::operator+=(const bigint& other) {

    std::string result;
    int i = this->_number.size() - 1;
    int j = other._number.size() - 1;
    int carry = 0;
    while(i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0)
            sum += this->_number[i--] - 48;
        if (j >= 0)
            sum += other._number[j--] - 48;
        result.insert(result.begin(), char(48 + (sum % 10)));
        carry = sum / 10;
    }
    this->_number = result;
    return *this;
}


bigint& bigint::operator++() {

    std::string result;
    int i = this->_number.size() - 1;
    int j = 0;
    int carry = 0;
    while(i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0)
            sum += this->_number[i--] - 48;
        if (j >= 0){
            sum += 1;
            j--;
        }
        result.insert(result.begin(), char(48 + (sum % 10)));
        carry = sum / 10;
    }
    this->_number = result;
    return *this;
}


bigint bigint::operator++(int) {

    std::string result;
    int i = this->_number.size() - 1;
    int j = 0;
    int carry = 0;
    while(i >= 0 || j >= 0 || carry) {
        int sum = carry;
        if (i >= 0)
            sum += this->_number[i--] - 48;
        if (j >= 0){
            sum += 1;
            j--;
        }
        result.insert(result.begin(), char(48 + (sum % 10)));
        carry = sum / 10;
    }
    bigint tmp(*this);
    this->_number = result;
    return tmp;
}

bigint bigint::operator<<(unsigned int n) const {
    bigint tmp(*this);
    if (tmp._number != "0"){
        tmp._number.append(n, '0');
    }
    return tmp;
}

bigint& bigint::operator<<=(unsigned int n) {
    if (this->_number == "0"){
        _number = "0";
        return *this;
    }
    this->_number.append(n, '0');
    return *this;
}
unsigned int to_uint(const bigint& other){
    std::istringstream strm(other.getNumber());
    unsigned int nmbr = 0;
    strm >> nmbr;
    return nmbr;
}
bigint& bigint::operator>>=(const bigint& other) {
    if (to_uint(other) >= other._number.size())
    {
        this->_number = "0";
        return *this;
    }
    this->_number.erase(this->_number.size() - to_uint(other));
    return *this;
}

bool bigint::operator<(const bigint& other) const {
    // If this number has fewer digits, it is smaller
    if (this->_number.size() != other._number.size()){
        return this->_number.size() < other._number.size();
    }
    // Compare digit strings lexicographically for equal-length numbers
    return this->_number < other._number;
}
bool bigint::operator>(const bigint& other) const {
    // If this number has fewer digits, it is smaller
    if (this->_number.size() != other._number.size()){
        return this->_number.size() > other._number.size();
    }
    // Compare digit strings lexicographically for equal-length numbers
    return this->_number > other._number;
}


std::ostream& operator<<(std::ostream& out, const bigint& big){
    out << big.getNumber();
    return out;
}