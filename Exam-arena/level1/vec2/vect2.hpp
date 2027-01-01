#ifndef VECT2_HPP
#define VECT2_HPP

# include <iostream>

class vect2 {
    private:
        int x;
        int y;
    public:
        vect2();
        vect2(int a, int b);
        vect2(const vect2& other);
        vect2& operator=(const vect2& other);
        ~vect2();

        int getX() const;
        int getY() const;

        int operator[](int n) const;
        int& operator[](int n);

        vect2 operator++(int);
        vect2& operator++();
        vect2 operator--(int);
        vect2& operator--();

        vect2& operator+=(const vect2& other);
        vect2& operator-=(const vect2& other);
        vect2& operator*=(const vect2& other);

        vect2& operator+=(int);
        vect2& operator-=(int);
        vect2& operator*=(int);

        vect2 operator*(int) const;
        vect2 operator+(int) const;
        vect2 operator-(int) const;

        vect2 operator+(const vect2& other) const;
        vect2 operator-(const vect2& other) const;
        vect2 operator*(const vect2& other) const;

        vect2 operator-();

        bool operator==(const vect2& other) const;
        bool operator!=(const vect2& other) const;

};
vect2 operator*(int n, const vect2& other);
vect2 operator+(int n, const vect2& other);
vect2 operator-(int n, const vect2& other);
std::ostream& operator<<(std::ostream& out, const vect2& other);
#endif