#ifndef AOC_2026_FRAC_H
#define AOC_2026_FRAC_H
#include <numeric>
#include <type_traits>





template<typename T> requires std::is_integral_v<T>
class Frac {
private:
	T numerator;
	T denominator;

public:
	Frac() : numerator(0), denominator(1) {}
	Frac(T numerator, T denominator) : numerator(numerator), denominator(denominator) {}

	template<typename U> requires std::is_integral_v<U> && std::is_convertible_v<T, U>
	Frac<U> cast() const {
		return {
			static_cast<U>(numerator),
			static_cast<U>(denominator)
		};
	}

	Frac shortened() const {
		T gcd = std::gcd(numerator, denominator);
		return {
			numerator / gcd,
			denominator / gcd
		};
	}

	Frac& shorten() {
		T gcd = std::gcd(numerator, denominator);
		numerator /= gcd;
		denominator /= gcd;
		return *this;
	}

	bool operator==(const T& v) const {
		if (numerator % denominator != 0) return false;
		return numerator / denominator == v;
	}

	constexpr std::strong_ordering operator<=>(const Frac &f) const {
		const auto f1 = shortened();
		const auto f2 = f.shortened();
		const auto lcm = std::lcm(f1.denominator, f2.denominator);
		const auto a1 = lcm / f1.denominator;
		const auto a2 = lcm / f2.denominator;
		const auto n1 = f1.numerator * a1;
		const auto n2 = f2.numerator * a2;
		if (n1 == n2) {
			return std::strong_ordering::equal;
		} else if (n1 < n2) {
			return std::strong_ordering::less;
		} else {
			return std::strong_ordering::greater;
		}
	}

	template<typename U> requires std::is_integral_v<U> && std::is_convertible_v<U, T>
	Frac& operator+(const Frac& f) const {
		if (denominator == f.denominator) {
			return {
				numerator + f.numerator,
				denominator
			};
		}

		const auto lcm = std::lcm(denominator, f.denominator);
		const auto a1 = lcm / denominator;
		const auto a2 = lcm / f.denominator;
		return {
			numerator * a1 + f.numerator * a2,
			lcm
		};
	}

	template<typename U> requires std::is_integral_v<U> && std::is_convertible_v<U, T>
	Frac& operator-(const Frac& f) const {
		if (denominator == f.denominator) {
			return {
				numerator - f.numerator,
				denominator
			};
		}

		const auto lcm = std::lcm(denominator, f.denominator);
		const auto a1 = lcm / denominator;
		const auto a2 = lcm / f.denominator;
		return {
			numerator * a1 - f.numerator * a2,
			lcm
		};
	}

	template<typename U> requires std::is_integral_v<U> && std::is_convertible_v<U, T>
	Frac& operator*(const Frac& f) const {
		auto r = Frac(numerator * f.numerator, denominator * f.denominator);
		return r.shortened();
	}

	template<typename U> requires std::is_integral_v<U> && std::is_convertible_v<U, T>
	Frac& operator/(const Frac& f) const {
		auto r = Frac(numerator * f.denominator, denominator * f.numerator);
		return r.shortened();
	}

	template<typename U> requires std::is_integral_v<U> && std::is_convertible_v<U, T>
	Frac& operator+=(const Frac& f) {
		if (denominator == f.denominator) {
			numerator += f.numerator;
			return *this;
		}

		const auto lcm = std::lcm(denominator, f.denominator);
		const auto a1 = lcm / denominator;
		const auto a2 = lcm / f.denominator;
		numerator *= a1;
		numerator += f.numerator * a2;
		denominator = lcm;
		return *this;
	}

	template<typename U> requires std::is_integral_v<U> && std::is_convertible_v<U, T>
	Frac& operator-=(const Frac& f) {
		if (denominator == f.denominator) {
			numerator -= f.numerator;
			return *this;
		}

		const auto lcm = std::lcm(denominator, f.denominator);
		const auto a1 = lcm / denominator;
		const auto a2 = lcm / f.denominator;
		numerator *= a1;
		numerator -= f.numerator * a2;
		denominator = lcm;
		return *this;
	}

	template<typename U> requires std::is_integral_v<U> && std::is_convertible_v<U, T>
	Frac& operator*=(const Frac& f) {
		numerator *= f.numerator;
		denominator *= f.denominator;
		shorten();
		return *this;
	}

	template<typename U> requires std::is_integral_v<U> && std::is_convertible_v<U, T>
	Frac& operator/=(const Frac& f) {
		numerator *= f.denominator;
		denominator *= f.numerator;
		shorten();
		return *this;
	}
};

typedef Frac<int32_t> Fraci;
typedef Frac<uint32_t> Fracu;
typedef Frac<int64_t> Fracl;
typedef Frac<uint64_t> Fracul;

#endif //AOC_2026_FRAC_H
