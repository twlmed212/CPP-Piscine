#ifndef VEC2_HPP
#define VEC2_HPP

# include <iostream>

class vect2 {   
    private:
        int a;
        int b;
    
    public:
        vect2();
        vect2(int i, int j);
        vect2(const vect2& other);
        ~vect2();
        vect2& operator=(const vect2& other);

        int getA() const;
        int getB() const;

        int operator[](unsigned int i) const;
        int& operator[](unsigned int i);

        vect2 operator++(int);
        vect2& operator++();

        vect2 operator--(int);
        vect2& operator--();

        vect2& operator+=(const vect2& other);
        vect2& operator-=(const vect2& other);
        vect2& operator*=(int n);

        vect2 operator*(unsigned int n) const;
        vect2 operator+(const vect2& other) const;
        vect2 operator-(const vect2& other) const;
        vect2 operator-() const;

        bool operator==(const vect2& other) const;
        bool operator!=(const vect2& other) const;
}; 
vect2 operator*(unsigned int n,const vect2& other);
std::ostream& operator<<(std::ostream& out, const vect2& other);

#endif