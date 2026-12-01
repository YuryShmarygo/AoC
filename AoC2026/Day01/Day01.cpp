#include "../common.h"

typedef vector<int> input_t;
input_t read_input(istream& is) 
{ 
	istream_iterator<int> start(is), end;
	input_t input(start, end); 
	return input; 
}

long long solve1(const input_t& input)
{
	long long res = 1;
	map<int, int> freq;
	for (auto i : input)
		freq[i]++;
	vector<pair<int, int>> freq_vec(freq.begin(), freq.end());
	sort(freq_vec.begin(), freq_vec.end(), [](const auto& a, const auto& b) { return a.second > b.second; });

	for (int i = 0; i < 3 && i < freq_vec.size(); ++i)
		res *= freq_vec[i].first;

	return res;
}
long long solve2(const input_t& input)
{
	long long res = 1;
	map<int, int> freq;
	for (auto i : input)
		freq[i]++;
	vector<pair<int, int>> freq_vec(freq.begin(), freq.end());
	sort(freq_vec.begin(), freq_vec.end(), [](const auto& a, const auto& b) { return a.second < b.second; });

	for (int i = 0; i < 3 && i < freq_vec.size(); ++i)
		res *= freq_vec[i].first;

	return res;
}

int main()
{
	test();
	ifstream is("Day01.txt");
	input_t input = read_input(is);

	cout << "Day1 Answer1: " << solve1(input) << endl;
	cout << "Day1 Answer2: " << solve2(input) << endl;
}
void test()
{
	auto test1 = R"(57
57
55
57
76
78
57
45
43
78
43
76
43
78
57
45
57
76
43
43
76)";

	auto is = stringstream(test1);
	auto input = read_input(is);
	cout << "Test1: " << solve1(input) << endl;
	cout << "Test2: " << solve2(input) << endl;
}
