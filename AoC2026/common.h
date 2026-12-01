#define _REGEX_MAX_COMPLEXITY_COUNT 0
#define _REGEX_MAX_STACK_COUNT 0

#include <iostream>
#include <iterator>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <list>
#include <map>
#include <set>
#include <algorithm>
#include <ctime>
#include <iomanip>
#include <regex>
#include <functional>
#include <numeric> 
#include <cstdlib>
#include <queue>
#include <chrono>
#include <ranges>
#include <array>
#include <cassert>

using namespace std;
using namespace chrono;
namespace r = std::ranges;
namespace v = std::ranges::views;
#define S(s) ((std::ostringstream&)(std::ostringstream() << s)).str()
#define C(s) S(s).c_str()
string ElapsedMs(const steady_clock::time_point& start)
{ return S(((duration<double, milli>(high_resolution_clock::now() - start)).count())); }
template <typename T> int sgn(T val) {
    return (T(0) < val) - (val < T(0));
}
void test();
vector<string> read_strings(istream& is)
{
	istream_iterator<string> start(is), end;
	return vector<string>(start, end);
}
vector<string> read_lines(istream& is)
{
	vector<string> res;
	string line;
	while(getline(is, line) && !line.empty())
		res.push_back(line);
	return res;
}
template<typename T> struct point_t
{
	T x;
	T y;
	bool operator==(const point_t<T>&) const = default;
	auto operator<=>(const point_t& point) const = default;
	bool operator<(const point_t&) const = default;
};
template<typename T> ostream& operator<<(ostream& os, const point_t<T>& p)
{ return os << "{" << p.x << ", " << p.y << "}"; }
template<typename T> point_t<T> operator+(const point_t<T>& p1, const point_t<T>& p2)
{ return {p1.x + p2.x, p1.y + p2.y}; }
template<typename T> point_t<T> operator-(const point_t<T>& p1, const point_t<T>& p2)
{ return {p1.x - p2.x, p1.y - p2.y}; }

typedef point_t<int> point;

template<typename T>
struct point_t3
{
	T x;
	T y;
	T z;
	bool operator==(const point_t3<T>&) const = default;
	auto operator<=>(const point_t3& point) const = default;
	bool operator<(const point_t3&) const = default;
};
template<typename T>
point_t3<T> operator+(const point_t3<T>& p1, const point_t3<T>& p2)
{
	return { p1.x + p2.x, p1.y + p2.y, p1.z + p2.z };
}
template<typename T>
point_t3<T> operator-(const point_t3<T>& p1, const point_t3<T>& p2)
{
	return { p1.x - p2.x, p1.y - p2.y, p1.z - p2.z };
}

typedef point_t3<int> point3;