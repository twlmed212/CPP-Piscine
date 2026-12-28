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
    bigint x ;
    x._number = result;
    return x;
}
std::ostream& operator<<(std::ostream& out, const bigint& other){
    out << other.getNumber();
    return out;
}
