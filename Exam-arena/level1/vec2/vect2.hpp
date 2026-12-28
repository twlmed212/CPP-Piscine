#ifndef VEC2_HPP
#define VEC2_HPP

# include <iostream>

class vect2 {
    private:
        int x;
        int y;
    public:
        //default constructure
        vect2();
        //parametrized constructure
        vect2(int a, int b);
        //copy constructure
        vect2(const vect2& other);
        //destructure
        ~vect2();
        // assign operation
        vect2& operator=(const vect2& other);

        int getX() const;
        int getY() const;
        int operator[](int i) const;// v[2];
        int &operator[](int i);// v[2] = 22

        vect2 &operator++();// pre
        vect2 operator++(int);// post

        vect2 &operator--();// pre
        vect2 operator--(int);// post

        vect2 &operator+=(const vect2& other);
        vect2 &operator-=(const vect2& other);

        vect2 operator*(int n) const;
        vect2 operator+(const vect2& other) const;
        vect2 operator-(const vect2& other) const;

        vect2 &operator*=(int n);
        vect2 operator-() const;

        bool operator==(const vect2& other) const;
        bool operator!=(const vect2& other) const;
};  
    
vect2 operator*(int scalar, const vect2& vector);
std::ostream& operator<<(std::ostream& out, vect2& other);
std::ostream& operator<<(std::ostream& out, const vect2& other);


#endif