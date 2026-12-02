#include "../common.h"


typedef vector<char> input_t;
input_t read_input(istream& is) 
{
	istream_iterator<char> start(is), end;
	input_t input(start, end);
	return input;
}
typedef string waypoint_t;

long long solve1(const input_t& input)
{
	waypoint_t w("roygbv");
	long long res = 0;
	waypoint_t::const_iterator it = w.begin();
	
	for (auto& i : input)
	{
		long long d = 1;
		++it;
		if (it == w.end())
			it = w.begin();
		while (*it != i)
		{
			++d;
			++it;
			if (it == w.end())
				it = w.begin();
		}
		res += d;
	}

	return res;
}
long long distance(const waypoint_t& w, char a, char b)
{
	int d = 1;
	auto it = find(w.begin(), w.end(), a);
	++it;
	if (it == w.end())
		it = w.begin();
	while (*it != b)
	{
		++d;
		++it;
		if (it == w.end())
			it = w.begin();
	}
	return d;
}
long long solve2(const input_t& input)
{
	waypoint_t w("roygbv");
	map<pair<char, char>, long long> dist;
	for (auto a : w)
		for (auto b : w)
			dist[{a, b}] = distance(w, a, b);

	map<char, int> p;
	for (auto a : input)
		p[a]++;

	long long res = 0;
	waypoint_t::const_iterator it = w.begin();
	while (!p.empty())
	{
		long long longest = 1;
		char a = p.begin()->first;
		for (auto i : p)
		{
			long long d = dist[{*it, i.first}];
			if (d > longest)
			{
				longest = d;
				a = i.first;
			}
		}
		auto itp = p.find(a);
		itp->second--;
		if (itp->second == 0)
			p.erase(itp);
		res += longest;
		for (; longest > 0; --longest)
		{
			++it;
			if (it == w.end())
				it = w.begin();
		}
	}

	return res;
}

int main()
{
	test();
	ifstream is("Day02.txt");
	input_t input = read_input(is);

	cout << "Day2 Answer1: " << solve1(input) << endl;
	cout << "Day2 Answer2: " << solve2(input) << endl;
}
void test()
{
	auto test1 = R"(obbvb)";

	auto is = stringstream(test1);
	auto input = read_input(is);
	cout << "Test1: " << solve1(input) << endl;
	auto test2 = R"(rybryb)";
	is = stringstream(test2);
	input = read_input(is);
	cout << "Test2: " << solve2(input) << endl;
}
