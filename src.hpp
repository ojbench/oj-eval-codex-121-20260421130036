#ifndef SJTU_SRC_HPP
#define SJTU_SRC_HPP

#include <iostream>
#include <iomanip>
#include <cmath>
#include <stdexcept>

namespace sjtu {

class divided_by_zero final : public std::exception {
  public:
    divided_by_zero() = default;
    ~divided_by_zero() override = default;
    const char *what() const noexcept override { return "complex divided by zero!"; }
};

inline int sign(double x) {
    const double eps = 1e-6;
    return (x > eps) - (x < -eps);
}

class complex {
  private:
    double a, b; // a + bi

  public:
    complex() : a(0.0), b(0.0) {}
    complex(double ra) : a(ra), b(0.0) {}
    complex(double ra, double ib) : a(ra), b(ib) {}

    double &real() { return a; }
    double &imag() { return b; }

    complex operator-() const { return complex(-a, -b); }
    complex operator~() const { return complex(a, -b); }

    complex operator+(const complex &rhs) const { return complex(a + rhs.a, b + rhs.b); }
    complex operator-(const complex &rhs) const { return complex(a - rhs.a, b - rhs.b); }
    complex operator*(const complex &rhs) const {
        return complex(a * rhs.a - b * rhs.b, a * rhs.b + b * rhs.a);
    }
    complex operator/(const complex &rhs) const {
        if (sign(rhs.a) == 0 && sign(rhs.b) == 0) {
            throw divided_by_zero();
        }
        double den = rhs.a * rhs.a + rhs.b * rhs.b;
        double re = (a * rhs.a + b * rhs.b) / den;
        double im = (b * rhs.a - a * rhs.b) / den;
        return complex(re, im);
    }

    complex &operator+=(const complex &rhs) {
        a += rhs.a; b += rhs.b; return *this;
    }
    complex &operator-=(const complex &rhs) {
        a -= rhs.a; b -= rhs.b; return *this;
    }
    complex &operator*=(const complex &rhs) {
        double ra = a * rhs.a - b * rhs.b;
        double ib = a * rhs.b + b * rhs.a;
        a = ra; b = ib; return *this;
    }
    complex &operator/=(const complex &rhs) {
        if (sign(rhs.a) == 0 && sign(rhs.b) == 0) {
            throw divided_by_zero();
        }
        double den = rhs.a * rhs.a + rhs.b * rhs.b;
        double ra = (a * rhs.a + b * rhs.b) / den;
        double ib = (b * rhs.a - a * rhs.b) / den;
        a = ra; b = ib; return *this;
    }

    bool operator==(const complex &rhs) const {
        const double eps = 1e-6;
        return std::fabs(a - rhs.a) < eps && std::fabs(b - rhs.b) < eps;
    }

    explicit operator bool() const { return sign(a) != 0 || sign(b) != 0; }

    friend std::ostream &operator<<(std::ostream &os, const complex &x) {
        std::ios::fmtflags f = os.flags();
        std::streamsize p = os.precision();
        os.setf(std::ios::fixed, std::ios::floatfield);
        os << std::setprecision(6);

        int sr = sign(x.a);
        int si = sign(x.b);
        double re = sr == 0 ? 0.0 : x.a;
        double im = si == 0 ? 0.0 : std::fabs(x.b);

        os << re;
        os << (si >= 0 ? '+' : '-');
        os << im << 'i';

        os.flags(f);
        os.precision(p);
        return os;
    }
};

} // namespace sjtu

#endif // SJTU_SRC_HPP

