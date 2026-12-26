#include "Complex.h"

auto deg(auto elem,int n) {
	for (int i = 1; i < n; ++i) {
		elem *= elem;
	}
	return elem;
}
void Complex::i_check(double& x,int& i, double& y) {
	while (i - 2 >= 0) {
		y *= -1;
		i -= 2;
	}
	if (i == 0) {
		x += y;
		y = 0;
	}
}

double Complex::arg_find() {
	if (this->x == 0 && this->y == 0)
	{
		throw "invalid complex chislo";
	}
	return std::acos(x / get_mod());
}

Complex::Complex(double _x, double _y):x(_x), y(_y) {
	/*x = _x;
	y = _y;*/
}

Complex::Complex(const Complex& rhs) : x(rhs.x), y(rhs.y), deg_i(rhs.deg_i) {
}

Complex::~Complex() noexcept {
}

double Complex::get_x() const noexcept { return x; }
double Complex::get_y() const noexcept { return y; }
double Complex::get_deg_i() const noexcept { return deg_i; }
double Complex::get_mod() {
	return sqrt(x * x + y * y);
}

void Complex::set_x(const double new_x) { x = new_x; }
void Complex::set_y(const double new_y) { y = new_y; }
void Complex::set_deg_i(const double new_deg_i) {
	deg_i = new_deg_i;
	i_check(x,deg_i, y);
}

Complex Complex::Sopr() {
	/*Complex temp(*this);
	temp.y = -this->y;*/
	return Complex(x, -y);
}

void Complex::trig_out() {
	std::cout << get_mod() << "(cos" << arg_find() << " + isin" << arg_find() <<")"<< '\n';
}

Complex& Complex::operator=(const Complex& rhs) {
	if (this != &rhs) {
		x = rhs.x;
		y = rhs.y;
		deg_i = rhs.deg_i;
	}
	return *this;
}
std::ostream& operator<<(std::ostream& out, const Complex& rhs) {
	if (rhs.y >= 0 && rhs.deg_i > 0) {
		out << rhs.x << " + " << 'i' << rhs.y << '\t';
	}
	if (rhs.y < 0 && rhs.deg_i > 0) out << rhs.x << " - " << 'i' << -rhs.y << '\t';

	if (rhs.deg_i == 0) {
		out << rhs.x << '\t';
	}
	return out;
}
std::istream& operator>>(std::istream& in,  Complex& rhs) {
	double new_x, new_y;
	std::cout << "set x: ";
	
	if (in >> new_x) {
		rhs.set_x(new_x);
	}
	std::cout << "set y: ";
	if (in >> new_y) {
		rhs.set_y(new_y);
		rhs.set_deg_i(1);
	}
	return in;
}

bool Complex::operator<(const Complex& rhs) const {
	if (this->x != rhs.x) {
		return this->x < rhs.x;
	}

	return this->y < rhs.y;
}
bool Complex::operator<=(const Complex& rhs) const {
	
	return *this < rhs || *this == rhs;
}
bool Complex::operator>(const Complex& rhs) const {
	return !(*this < rhs) && *this != rhs;
}
bool Complex::operator>=(const Complex& rhs) const {
	
	return !(*this < rhs) || *this == rhs;
}
bool Complex::operator==(const Complex& rhs) const {
	if (this->x == rhs.x) return this->x == rhs.x;
	return this->y == rhs.y;
}
bool Complex::operator!=(const Complex& rhs) const {
	;
	return !(*this == rhs);
}



Complex Complex::operator^(const int& n) {
	double r = std::pow(get_mod(), n);
	double phi = arg_find() * n;
	double new_x = r * std::cos(phi);
	double new_y = r * std::sin(phi);

	if (std::abs(new_x) < 1e-9) new_x = 0.0;
	if (std::abs(new_y) < 1e-9) new_y = 0.0;

	return Complex(new_x, new_y);
}
Complex Complex::operator+(const Complex& rhs) {
	Complex temp(*this);
	return temp += rhs;
}
Complex Complex::operator-(const Complex& rhs) {
	Complex temp(*this);
	return temp -= rhs;
}
Complex Complex::operator*(const Complex& rhs) {
	Complex temp(*this);
	Complex res;
	return res *= temp;
}
Complex Complex::operator/(const Complex& rhs) {
	if (rhs == 0) {
		throw "rhs can't be 0";
	}
	Complex temp(*this);
	Complex res;
	return res *= temp;
}

Complex& Complex::operator+=(const Complex& rhs) {
	this->x  += rhs.x;
	this->y += rhs.y;
	return *this;
}
Complex& Complex::operator-=(const Complex& rhs) {
	this->x -= rhs.x;
	this->y = rhs.y;
	return *this;
}
Complex& Complex::operator*=(const Complex& rhs) {
	Complex temp(*this);
	Complex res;
	res.x = temp.x * rhs.x - temp.y * rhs.y;
	res.y = temp.y * rhs.x + temp.x * rhs.y;
	*this = res;
	return *this;
}
Complex& Complex::operator/=(const Complex& rhs) {
	if (rhs == 0) {
		throw "rhs can't be 0";
	}
	Complex temp(*this);
	Complex res;
	res.x = (temp.x * rhs.x + temp.y * rhs.y) / (rhs.x * rhs.x + rhs.y * rhs.y);
	res.y = (temp.y * rhs.x - temp.x * rhs.y) / (rhs.x * rhs.x + rhs.y * rhs.y);
	*this = res;
	return *this;
}



Complex operator+(const double& lhs, const Complex& rhs) {
	return Complex(rhs.get_x() + lhs, rhs.get_y());
}
Complex operator-(const double& lhs, const Complex& rhs) {
	return Complex(lhs - rhs.get_x() , -rhs.get_y());
}
Complex operator*(const double& lhs, const Complex& rhs) {
	return Complex(lhs * rhs.get_x(), lhs * rhs.get_y());
}
Complex operator/(const double& lhs, const Complex& rhs) {
	if (rhs == 0) {
		throw "rhs can't be 0";
	}
	return Complex((lhs * rhs.get_x()) / (rhs.get_x() * rhs.get_x() + rhs.get_y() * rhs.get_y()), (-lhs * rhs.get_y()) / (rhs.get_x() * rhs.get_x() + rhs.get_y() * rhs.get_y()));
}

//++,--
Complex& Complex::operator++() {
	return *this += 1;
}
Complex& Complex::operator--() {
	return *this -= 1;
}
Complex Complex::operator++(int rhs) {
	Complex temp(*this);
	++(*this);
	return temp;
}
Complex Complex::operator--(int rhs) {
	Complex temp(*this);
	--(*this);
	return temp;
}


Complex Complex::operator+(const double& rhs) {
	Complex temp(*this += rhs);
	
	return temp;
}
Complex Complex::operator-(const double& rhs) {
	Complex temp(*this);
	temp.x -= rhs;
	return temp;
}
Complex Complex::operator*(const double& rhs) {
	Complex temp(*this);
	temp.x *= rhs;
    temp.y *= rhs;
	return temp;
}
Complex Complex::operator/(const double& rhs) {
	if (rhs == 0) {
		throw "rhs can't be 0";
	}
	Complex temp(*this);
	temp.x /= rhs;
	temp.y /= rhs;
	return temp;
}

Complex& Complex::operator+=(const double& rhs) {
	this->x += rhs;
	return *this;
}
Complex& Complex::operator-=(const double& rhs) {
	this->x -= rhs;
	return *this;
}
Complex& Complex::operator*=(const double& rhs) {
	this->x *= rhs;
	this->y *= rhs;
	return *this;
}
Complex& Complex::operator/=(const double& rhs) {
	if (rhs == 0) {
		throw "rhs can't be 0";
	}
	this->x /= rhs;
	this->y /= rhs;
	return *this;
}

