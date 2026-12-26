#include "Fraction.h"


static int32_t my_gcd(int32_t a, int32_t b)
{
	if (a < 0) a = -a;
	if (b < 0) b = -b;
	if (a == b) return a;
	if (a > b) std::swap(a, b);
	while (a)
	{
		b %= a;
		std::swap(a, b);
	}
	return b;
}

void Fraction::reduce() noexcept
{
	if (denominator < 0) {
		numerator = -numerator;
		denominator = -denominator;
	}
	int32_t gcd = my_gcd(numerator, denominator);
	if (gcd > 1 && denominator != 0)
	{
		numerator /= gcd;
		denominator /= gcd;
	}
}

Fraction::Fraction(int32_t _numerator, int32_t _denominator)
{
	if (_denominator == 0) throw "на ноль делить очень-очень плохо";
	numerator = _numerator;
	denominator = _denominator;
	reduce();
}

Fraction::Fraction(const Fraction& rhs) : denominator(rhs.denominator), numerator(rhs.numerator) {}
Fraction::~Fraction() noexcept {}

int32_t Fraction::get_numerator() const noexcept { return numerator; }
int32_t Fraction::get_denominator() const noexcept { return denominator; }

void Fraction::set_denominator(const int32_t new_denominator)
{
	if (new_denominator == 0) throw "на ноль делить очень-очень плохо";
	denominator = new_denominator;
	reduce();
}

void Fraction::set_numerator(const int32_t new_numerator) noexcept
{
	numerator = new_numerator;
	reduce();
}

Fraction& Fraction::operator=(const Fraction& rhs)
{
	if (this != &rhs)
	{
		this->denominator = rhs.denominator;
		this->numerator = rhs.numerator;
	}
	return *this;
}

Fraction Fraction::operator-() const
{
	return Fraction(-numerator, denominator);
}

Fraction& Fraction::operator++()
{
	numerator += denominator;
	reduce();
	return *this;
}

Fraction Fraction::operator++(int32_t)
{
	Fraction temp = *this;
	numerator += denominator;
	reduce();
	return temp;
}

Fraction& Fraction::operator--()
{
	numerator -= denominator;
	reduce();
	return *this;
}

Fraction Fraction::operator--(int32_t)
{
	Fraction temp = *this;
	numerator -= denominator;
	reduce();
	return temp;
}

Fraction& Fraction::operator+=(const Fraction& rhs)
{
	numerator = numerator * rhs.denominator + rhs.numerator * denominator;
	denominator *= rhs.denominator;
	reduce();
	return *this;
}

Fraction& Fraction::operator-=(const Fraction& rhs)
{
	numerator = numerator * rhs.denominator - rhs.numerator * denominator;
	denominator *= rhs.denominator;
	reduce();
	return *this;
}

Fraction& Fraction::operator*=(const Fraction& rhs)
{
	numerator *= rhs.numerator;
	denominator *= rhs.denominator;
	reduce();
	return *this;
}

Fraction& Fraction::operator/=(const Fraction& rhs)
{
	if (rhs.numerator == 0) throw "на ноль делить очень-очень плохо";
	numerator *= rhs.denominator;
	denominator *= rhs.numerator;
	reduce();
	return *this;
}

Fraction& Fraction::operator+=(const int32_t rhs)
{
	numerator += rhs * denominator;
	reduce();
	return *this;
}

Fraction& Fraction::operator-=(const int32_t rhs)
{
	numerator -= rhs * denominator;
	reduce();
	return *this;
}

Fraction& Fraction::operator*=(const int32_t rhs)
{
	numerator *= rhs;
	reduce();
	return *this;
}

Fraction& Fraction::operator/=(const int32_t rhs)
{
	if (rhs == 0) throw "на ноль делить очень-очень плохо";
	denominator *= rhs;
	reduce();
	return *this;
}

Fraction Fraction::operator+(const Fraction& rhs) const
{
	Fraction temp(*this);
	temp += rhs;
	return temp;
}

Fraction Fraction::operator-(const Fraction& rhs) const
{
	Fraction temp(*this);
	temp -= rhs;
	return temp;
}

Fraction Fraction::operator*(const Fraction& rhs) const
{
	Fraction temp(*this);
	temp *= rhs;
	return temp;
}

Fraction Fraction::operator/(const Fraction& rhs) const
{
	Fraction temp(*this);
	temp /= rhs;
	return temp;
}

Fraction Fraction::operator+(const int32_t rhs) const
{
	Fraction temp(*this);
	temp += rhs;
	return temp;
}

Fraction Fraction::operator-(const int32_t rhs) const
{
	Fraction temp(*this);
	temp -= rhs;
	return temp;
}

Fraction Fraction::operator*(const int32_t rhs) const
{
	Fraction temp(*this);
	temp *= rhs;
	return temp;
}

Fraction Fraction::operator/(const int32_t rhs) const
{
	Fraction temp(*this);
	temp /= rhs;
	return temp;
}

bool Fraction::operator==(const Fraction& rhs) const
{
	return numerator == rhs.numerator && denominator == rhs.denominator;
}

bool Fraction::operator!=(const Fraction& rhs) const
{
	return !(*this == rhs);
}

bool Fraction::operator<(const Fraction& rhs) const
{
	return numerator * rhs.denominator < rhs.numerator * denominator;
}

bool Fraction::operator>(const Fraction& rhs) const
{
	return rhs < *this;
}

std::ostream& operator<<(std::ostream& out, const Fraction& rhs)
{
	out << rhs.numerator << "/" << rhs.denominator;
	return out;
}

std::istream& operator>>(std::istream& in, Fraction& rhs)
{
	char slash;
	in >> rhs.numerator >> slash >> rhs.denominator;
	rhs.reduce();
	return in;
}

Fraction operator+(const int32_t lhs, const Fraction& rhs)
{
	return rhs + lhs;
}

Fraction operator-(const int32_t lhs, const Fraction& rhs)
{
	return Fraction(lhs) - rhs;
}

Fraction operator*(const int32_t lhs, const Fraction& rhs)
{
	return rhs * lhs;
}

Fraction operator/(const int32_t lhs, const Fraction& rhs)
{
	return Fraction(lhs) / rhs;
}