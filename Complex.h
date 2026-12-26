#ifndef COMPLEX_H
#define COMPLEX_H
#include <iostream>
#include <fstream>
#include <cstdint>
#include <algorithm>
#include <cmath>

class Complex {
private:
	double x;
	double y;
	int deg_i = 1;
	void i_check(double&, int&, double&);

public:
	Complex(double = 0.0, double = 0.0);
	Complex(const Complex&);
	~Complex() noexcept;
	double get_x() const noexcept;
	double get_y() const noexcept;//геттеры
	double get_mod();
	double get_deg_i() const noexcept;
	void set_x(const double);//сетеры
	void set_y(const double);
	void set_deg_i(const double);
	double arg_find();
	void trig_out();

	bool operator< (const Complex&) const;
	bool operator> (const Complex&) const;
	bool operator<= (const Complex&) const;
	bool operator>= (const Complex&) const;
	bool operator== (const Complex&) const;
	bool operator!= (const Complex&) const;

	Complex Sopr();
	Complex& operator=(const Complex&);
	
	Complex operator+(const Complex&);
	Complex operator-(const Complex&);
	Complex operator*(const Complex&);
	Complex operator/(const Complex&);
	Complex operator^(const int&);
	Complex operator+(const double&);
	Complex operator-(const double&);
	Complex operator*(const double&);
	Complex operator/(const double&);

	Complex& operator++();
	Complex& operator--();
	Complex operator++(int);
	Complex operator--(int);

	Complex& operator+=(const Complex&);
	Complex& operator-=(const Complex&);
	Complex& operator*=(const Complex&);
	Complex& operator/=(const Complex&);
	Complex& operator+=(const double&);
	Complex& operator-=(const double&);
	Complex& operator*=(const double&);
	Complex& operator/=(const double&);

	friend std::ostream& operator<<(std::ostream&, const Complex&);
	friend std::istream& operator>>(std::istream&, Complex&);

	friend Complex operator+(const double&, const Complex&);
	friend Complex operator-(const double&, const Complex&);
	friend Complex operator*(const double&, const Complex&);
	friend Complex operator/(const double&, const Complex&);
};

#endif