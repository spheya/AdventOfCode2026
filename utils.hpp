#pragma once

#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iostream>
#include <ranges>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

[[nodiscard]] inline std::string readFileContents(const std::filesystem::path& path) noexcept {
	std::ifstream file(path, std::ios::ate | std::ios::binary);
	if(!file) return {};
	auto fileSize = file.tellg();
	if(fileSize < 0) return {};
	std::string data(std::string::size_type(fileSize), '\0');
	file.seekg(0);
	if(!file.read(data.data(), std::streamsize(fileSize))) return {};
	return data;
}

template<typename Func>
inline constexpr void splitLines(std::string_view str, Func&& func) noexcept(std::is_nothrow_invocable_v<Func&, std::string_view>) {
	for(const auto subrange : std::views::split(str, '\n')) {
		std::string_view line(subrange.begin(), subrange.end());
		if(!line.empty() && line.back() == '\r') line.remove_suffix(1);
		func(std::forward<std::string_view>(line));
	}
}

[[nodiscard]] inline constexpr std::vector<std::string_view> splitLines(std::string_view str) noexcept {
	std::vector<std::string_view> result;
	splitLines(str, [&](std::string_view&& view) { result.emplace_back(std::forward<std::string_view>(view)); });
	return result;
}

[[nodiscard]] inline constexpr std::string_view trim(std::string_view str, std::string_view characters = " \t\r\n") noexcept {
	size_t start = str.find_first_not_of(characters);
	if(start == std::string_view::npos) return {};
	return std::string_view(str.data() + start, str.find_last_not_of(characters) - start + 1);
}

template<typename T, size_t Size>
struct vec;

template<typename T>
struct vec<T, 2> {
	T x{};
	T y{};

	constexpr vec() noexcept = default;
	constexpr vec(T x, T y) noexcept : x(x), y(y) {}

	friend auto operator<=>(const vec<T, 2>& lhs, const vec<T, 2>& rhs) noexcept = default;

	// clang-format off
	vec<T, 2>& operator+=(vec<T, 2> rhs) noexcept { x += rhs.x; y += rhs.y; return *this; }
	vec<T, 2>& operator-=(vec<T, 2> rhs) noexcept { x -= rhs.x; y -= rhs.y; return *this; }
	vec<T, 2>& operator*=(vec<T, 2> rhs) noexcept { x *= rhs.x; y *= rhs.y; return *this; }
	vec<T, 2>& operator/=(vec<T, 2> rhs) noexcept { x /= rhs.x; y /= rhs.y; return *this; }
	vec<T, 2>& operator+=(T scalar) noexcept { x += scalar; y += scalar; return *this; }
	vec<T, 2>& operator-=(T scalar) noexcept { x -= scalar; y -= scalar; return *this; }
	vec<T, 2>& operator*=(T scalar) noexcept { x *= scalar; y *= scalar; return *this; }
	vec<T, 2>& operator/=(T scalar) noexcept { x /= scalar; y /= scalar; return *this; }
	[[nodiscard]] vec<T, 2> operator+(vec<T, 2> rhs) const noexcept { return { x + rhs.x, y + rhs.y }; }
	[[nodiscard]] vec<T, 2> operator-(vec<T, 2> rhs) const noexcept { return { x - rhs.x, y - rhs.y }; }
	[[nodiscard]] vec<T, 2> operator*(vec<T, 2> rhs) const noexcept { return { x * rhs.x, y * rhs.y }; }
	[[nodiscard]] vec<T, 2> operator/(vec<T, 2> rhs) const noexcept { return { x / rhs.x, y / rhs.y }; }
	[[nodiscard]] vec<T, 2> operator+(T scalar) const noexcept { return { x + scalar, y + scalar }; }
	[[nodiscard]] vec<T, 2> operator-(T scalar) const noexcept { return { x - scalar, y - scalar }; }
	[[nodiscard]] vec<T, 2> operator*(T scalar) const noexcept { return { x * scalar, y * scalar }; }
	[[nodiscard]] vec<T, 2> operator/(T scalar) const noexcept { return { x / scalar, y / scalar }; }
	[[nodiscard]] friend vec<T, 2> operator+(T scalar, vec<T, 2> vec) noexcept { return { scalar + vec.x, scalar + vec.y }; }
	[[nodiscard]] friend vec<T, 2> operator-(T scalar, vec<T, 2> vec) noexcept { return { scalar - vec.x, scalar - vec.y }; }
	[[nodiscard]] friend vec<T, 2> operator*(T scalar, vec<T, 2> vec) noexcept { return { scalar * vec.x, scalar * vec.y }; }
	[[nodiscard]] friend vec<T, 2> operator/(T scalar, vec<T, 2> vec) noexcept { return { scalar / vec.x, scalar / vec.y }; }
	// clang-format on
};

template<typename T>
struct vec<T, 3> {
	T x{};
	T y{};
	T z{};

	constexpr vec() noexcept = default;
	constexpr vec(T x, T y, T z) noexcept : x(x), y(y), z(z) {}

	friend auto operator<=>(const vec<T, 3>& lhs, const vec<T, 3>& rhs) noexcept = default;

	// clang-format off
	vec<T, 3>& operator+=(vec<T, 3> rhs) noexcept { x += rhs.x; y += rhs.y; z += rhs.z; return *this; }
	vec<T, 3>& operator-=(vec<T, 3> rhs) noexcept { x -= rhs.x; y -= rhs.y; z -= rhs.z; return *this; }
	vec<T, 3>& operator*=(vec<T, 3> rhs) noexcept { x *= rhs.x; y *= rhs.y; z *= rhs.z; return *this; }
	vec<T, 3>& operator/=(vec<T, 3> rhs) noexcept { x /= rhs.x; y /= rhs.y; z /= rhs.z; return *this; }
	vec<T, 3>& operator+=(T scalar) noexcept { x += scalar; y += scalar; z += scalar; return *this; }
	vec<T, 3>& operator-=(T scalar) noexcept { x -= scalar; y -= scalar; z -= scalar; return *this; }
	vec<T, 3>& operator*=(T scalar) noexcept { x *= scalar; y *= scalar; z *= scalar; return *this; }
	vec<T, 3>& operator/=(T scalar) noexcept { x /= scalar; y /= scalar; z /= scalar; return *this; }
	[[nodiscard]] vec<T, 3> operator+(vec<T, 3> rhs) const noexcept { return { x + rhs.x, y + rhs.y, z + rhs.z }; }
	[[nodiscard]] vec<T, 3> operator-(vec<T, 3> rhs) const noexcept { return { x - rhs.x, y - rhs.y, z - rhs.z }; }
	[[nodiscard]] vec<T, 3> operator*(vec<T, 3> rhs) const noexcept { return { x * rhs.x, y * rhs.y, z * rhs.z }; }
	[[nodiscard]] vec<T, 3> operator/(vec<T, 3> rhs) const noexcept { return { x / rhs.x, y / rhs.y, z / rhs.z }; }
	[[nodiscard]] vec<T, 3> operator+(T scalar) const noexcept { return { x + scalar, y + scalar, z + scalar }; }
	[[nodiscard]] vec<T, 3> operator-(T scalar) const noexcept { return { x - scalar, y - scalar, z - scalar }; }
	[[nodiscard]] vec<T, 3> operator*(T scalar) const noexcept { return { x * scalar, y * scalar, z * scalar }; }
	[[nodiscard]] vec<T, 3> operator/(T scalar) const noexcept { return { x / scalar, y / scalar, z / scalar }; }
	[[nodiscard]] friend vec<T, 3> operator+(T scalar, vec<T, 3> vec) noexcept { return { scalar + vec.x, scalar + vec.y, scalar + vec.z }; }
	[[nodiscard]] friend vec<T, 3> operator-(T scalar, vec<T, 3> vec) noexcept { return { scalar - vec.x, scalar - vec.y, scalar - vec.z }; }
	[[nodiscard]] friend vec<T, 3> operator*(T scalar, vec<T, 3> vec) noexcept { return { scalar * vec.x, scalar * vec.y, scalar * vec.z }; }
	[[nodiscard]] friend vec<T, 3> operator/(T scalar, vec<T, 3> vec) noexcept { return { scalar / vec.x, scalar / vec.y, scalar / vec.z }; }
	// clang-format on
};

using vec2 = vec<int64_t, 2>;
using fvec2 = vec<double, 2>;
using vec3 = vec<int64_t, 3>;
using fvec3 = vec<double, 3>;

template<typename Func>
inline constexpr auto apply(vec2& vec, Func&& func) {
	if constexpr(std::is_same_v<decltype(std::invoke(func, vec.x)), void>) {
		std::invoke(func, vec.x);
		std::invoke(func, vec.y);
	} else {
		return ::vec<decltype(std::invoke(func, vec.x)), 2>{ .x = std::invoke(func, vec.x), .y = std::invoke(func, vec.y) };
	}
}

template<typename Func>
inline constexpr auto apply(vec3& vec, Func&& func) {
	if constexpr(std::is_same_v<decltype(std::invoke(func, vec.x)), void>) {
		std::invoke(func, vec.x);
		std::invoke(func, vec.y);
		std::invoke(func, vec.z);
	} else {
		return ::vec<decltype(std::invoke(func, vec.x)), 3>{ .x = std::invoke(func, vec.x),
			                                                 .y = std::invoke(func, vec.y),
			                                                 .z = std::invoke(func, vec.z) };
	}
}

template<typename T, typename Func>
inline constexpr auto apply(const vec<T, 2>& vec, Func&& func) {
	if constexpr(std::is_same_v<decltype(std::invoke(func, vec.x)), void>) {
		std::invoke(func, vec.x);
		std::invoke(std::forward<Func>(func), vec.y);
	} else {
		return ::vec<decltype(std::invoke(func, vec.x)), 2>{ .x = std::invoke(func, vec.x), .y = std::invoke(func, vec.y) };
	}
}

template<typename T, typename Func>
inline constexpr auto apply(const vec<T, 3>& vec, Func&& func) {
	if constexpr(std::is_same_v<decltype(std::invoke(func, vec.x)), void>) {
		std::invoke(func, vec.x);
		std::invoke(func, vec.y);
		std::invoke(func, vec.z);
	} else {
		return ::vec<decltype(std::invoke(func, vec.x)), 3>{ .x = std::invoke(func, vec.x),
			                                                 .y = std::invoke(func, vec.y),
			                                                 .z = std::invoke(func, vec.z) };
	}
}

template<typename T>
[[nodiscard]] inline constexpr bool inBounds(vec<T, 2> p, vec<T, 2> min, vec<T, 2> max) noexcept {
	return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y;
}

template<typename T>
[[nodiscard]] inline constexpr bool inBounds(vec<T, 3> p, vec<T, 3> min, vec<T, 3> max) noexcept {
	return p.x >= min.x && p.x <= max.x && p.y >= min.y && p.y <= max.y && p.z >= min.z && p.z <= max.z;
}

template<typename T>
[[nodiscard]] inline constexpr T manhattan(T a, T b = {}) noexcept {
	return a >= b ? (a - b) : (b - a);
}

template<typename T>
[[nodiscard]] inline constexpr T manhattan(vec<T, 2> a, vec<T, 2> b = {}) noexcept {
	return manhattan(a.x, b.x) + manhattan(a.y, b.y);
}

template<typename T>
[[nodiscard]] inline constexpr T manhattan(vec<T, 3> a, vec<T, 3> b = {}) noexcept {
	return manhattan(a.x, b.x) + manhattan(a.y, b.y) + manhattan(a.z, b.z);
}

template<typename T>
struct Grid {
public:
	Grid() noexcept = default;
	Grid(size_t width, size_t height, const T& fallback = {}) :
	    m_width(width), m_height(height), m_data(new T[width * height]()), m_fallback(fallback) {}
	Grid(const Grid& other) :
	    m_width(other.m_width), m_height(other.m_height), m_data(new T[other.m_width * other.m_height]()), m_fallback(other.m_fallback) {
		if constexpr(std::is_trivially_copyable_v<T>) {
			memcpy(m_data, other.m_data, m_width * m_height * sizeof(T));
		} else {
			for(size_t i = 0; i < m_width * m_height; ++i) m_data[i] = other.m_data[i];
		}
	}
	Grid& operator=(const Grid& other) {
		if(&other == this) return *this;
		delete[] m_data;

		m_width = other.m_width;
		m_height = other.m_height;
		m_data = new T[other.m_width * other.m_height]();
		m_fallback = other.m_fallback;

		if constexpr(std::is_trivially_copyable_v<T>) {
			memcpy(m_data, other.m_data, m_width * m_height * sizeof(T));
		} else {
			for(size_t i = 0; i < m_width * m_height; ++i) m_data[i] = other.m_data[i];
		}
		return *this;
	}
	Grid(Grid&& other) noexcept : m_width(other.m_width), m_height(other.m_height), m_data(other.m_data), m_fallback(other.m_fallback) {
		other.m_data = nullptr;
	}
	Grid& operator=(Grid&& other) noexcept {
		if(&other == this) return *this;
		delete[] m_data;

		m_width = other.m_width;
		m_height = other.m_height;
		m_data = other.m_data;
		m_fallback = other.m_fallback;

		other.m_data = nullptr;
		return *this;
	}
	~Grid() { delete[] m_data; }

	T& at(size_t x, size_t y) noexcept { return m_data[x + y * m_width]; }

	T& at(vec2 p) noexcept { return m_data[size_t(p.x) + size_t(p.y) * m_width]; }

	const T& get(size_t x, size_t y) const noexcept {
		if(x < m_width && y < m_height) return m_data[x + y * m_width];
		return m_fallback;
	}

	const T& get(vec2 p) const noexcept {
		if(p.x >= 0 && p.y >= 0 && size_t(p.x) < m_width && size_t(p.y) < m_height) return m_data[size_t(p.x) + size_t(p.y) * m_width];
		return m_fallback;
	}

	size_t width() const noexcept { return m_width; }
	size_t height() const noexcept { return m_height; }
	size_t size() const noexcept { return m_width * m_height; }
	T* begin() noexcept { return m_data; }
	T* end() noexcept { return m_data + m_width * m_height; }
	const T* begin() const noexcept { return m_data; }
	const T* end() const noexcept { return m_data + m_width * m_height; }
	T* data() noexcept { return m_data; }
	const T* data() const noexcept { return m_data; }

	template<typename Func>
	auto map(Func&& func) const {
		using NewT = decltype(std::invoke(func, *m_data));
		Grid<NewT> result(m_width, m_height);
		for(size_t i = 0; i < m_width * m_height; ++i) result.data()[i] = std::invoke(func, m_data[i]);
		return result;
	}

	Grid<char> asciiMap(std::string_view characters) const {
		return map([&](const T& t) {
			size_t idx = 0;
			if constexpr(std::is_signed_v<T>) {
				if(t > T(0)) idx = size_t(t);
			} else {
				idx = size_t(t);
			}
			return characters[std::min(idx, characters.size() - 1)];
		});
	}

	void print(std::string_view separator = "", bool doubleWidth = false) const {
		for(size_t y = 0; y < m_height; ++y) {
			for(size_t x = 0; x < m_width; ++x) {
				if(doubleWidth) std::cout << m_data[x + y * m_width];
				std::cout << m_data[x + y * m_width] << separator;
			}
			std::cout << '\n';
		}
	}

private:
	size_t m_width = 0;
	size_t m_height = 0;
	T* m_data = nullptr;
	T m_fallback = {};
};

inline std::vector<double> gaussJordan(Grid<double> mat, std::vector<double> v) {
	size_t row = 0;
	std::vector<size_t> pivotCols;
	pivotCols.reserve(std::min(mat.width(), mat.height()));

	for(size_t col = 0; col < mat.width() && row < mat.height(); ++col) {
		size_t bestRow = row;
		double maxVal = std::abs(mat.at(col, row));
		for(size_t i = row + 1; i < mat.height(); ++i) {
			double val = std::abs(mat.at(col, i));
			if(val > maxVal) {
				maxVal = val;
				bestRow = i;
			}
		}

		if(maxVal < 1e-8) continue;
		if(bestRow != row) {
			for(size_t i = col; i < mat.width(); ++i) std::swap(mat.at(i, row), mat.at(i, bestRow));
			std::swap(v[row], v[bestRow]);
		}
		double pivotVal = mat.at(col, row);
		for(size_t i = col; i < mat.width(); ++i) mat.at(i, row) /= pivotVal;
		v[row] /= pivotVal;

		for(size_t i = 0; i < mat.height(); ++i) {
			if(i == row) continue;
			double factor = mat.at(col, i);
			if(std::abs(factor) < 1e-8) continue;
			mat.at(col, i) = 0.0;
			for(size_t k = col + 1; k < mat.width(); ++k) mat.at(k, i) -= factor * mat.at(k, row);
			v[i] -= factor * v[row];
		}

		pivotCols.push_back(col);
		++row;
	}

	for(size_t i = row; i < mat.height(); ++i)
		if(std::abs(v[i]) > 1e-8) return {};

	std::vector<double> result(mat.width());
	for(size_t i = 0; i < pivotCols.size(); ++i) result[pivotCols[i]] = v[i];
	return result;
}

namespace std {

	template<typename T>
	struct hash<vec<T, 2>> {
		size_t operator()(const ::vec<T, 2>& v) const noexcept {
			size_t seed = std::hash<T>{}(v.x);
			seed ^= std::hash<T>{}(v.y) + 0x9E3779B97f4A7C55ull + (seed << 6) + (seed >> 2);
			return seed;
		}
	};

	template<typename T>
	struct hash<vec<T, 3>> {
		size_t operator()(const ::vec<T, 3>& v) const noexcept {
			size_t seed = std::hash<T>{}(v.x);
			seed ^= std::hash<T>{}(v.y) + 0x9E3779B97f4A7C55ull + (seed << 6) + (seed >> 2);
			seed ^= std::hash<T>{}(v.z) + 0x9E3779B97f4A7C55ull + (seed << 6) + (seed >> 2);
			return seed;
		}
	};

} // namespace std
