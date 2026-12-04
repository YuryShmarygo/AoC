#include "../common.h"

typedef vector<string> input_t;
input_t read_input(istream& is)
{
	return read_strings(is);
}

bool is_p(const string& s, int n)
{
	for (int i = 0; i < n; ++i)
	{
		char c = s[i];
		for (int j = i + n; j < s.size(); j += n)
		{
			if (s[j] == '?')
				continue;
			if (c != '?' && c != s[j])
				return false;
			c = s[j];
		}
	}
	return true;
}
long long min_p(const string& s)
{
	long long res = 1;
	for (; res < s.size(); ++res)
	{
		if (is_p(s, res))
			break;
	}
	return res;
}


long long solve1(const input_t& input)
{
	return accumulate(input.begin(), input.end(), 0LL, [](long long acc, const string& s) {return acc + min_p(s);});
}



long long solve2(const input_t& input)
{
	stringstream ss;
	r::copy(input, ostream_iterator<string>(ss, ""));
	string s = ss.str();
	return min_p(s);
}

int main()
{
	test();
	ifstream is("Day04.txt");
	input_t input = read_input(is);

	cout << "Day4 Answer1: " << solve1(input) << endl;
	cout << "Day4 Answer2: " << solve2(input) << endl;
}
void test()
{
	auto test1 = R"(rgbrgbrgbr
?rv
o??v???y
??bg?v??
??b?????
???)";

	auto is = stringstream(test1);
	auto input = read_input(is);
	cout << "Test1: " << solve1(input) << endl;

	auto test2 = R"(rro??
?g
?g???
??r?????
??g?
??
yy?v?o
???v
b?g??
?y??v?or
????r?o
??
?????
?r??v?r)";
	is = stringstream(test2); input = read_input(is);
	cout << "Test2: " << solve2(input) << endl;
}
