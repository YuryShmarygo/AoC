#include "../common.h"


typedef vector<string> input_t;
input_t read_input(istream& is)
{
	return read_strings(is);
}

long long solve1(const input_t& input)
{
	long long res = 0;
	for (int i = 0; i < input.size(); ++i)
	{
		for (int j = 0; j < input[i].size(); ++j)
		{
			if (input[i][j] == '#')
			{
				int dm = min( (int)input[i].size() - j,  (int)input.size() - i );
				for (int d = 1; d < dm; ++d)
				{
					if (input[i + d][j + d] == '#' && input[i + d][j] == '#' && input[i][j + d] == '#')
					{
						res++;
					}
				}
			}
		}
	}
	return res;
}

long long solve2(const input_t& input)
{
	long long res = 0;
	for (int i = 0; i < input.size(); ++i)
	{
		for (int j = 0; j < input[i].size(); ++j)
		{
			if (input[i][j] == '#')
			{
				int dm = (int)input[i].size() - j + (int)input.size() - i;
				for (int d = 1; d < dm; ++d)
				{
					for (int r = 0; r < d; ++r)
					{
						int dx = d - r;
						int dy = r;
						if (i + dy < input.size() && j + dx < input[i].size() 
							&& i + dy + dx < input.size() && j + dx - dy >= 0 && j + dx - dy < input[i].size()
							&& i + dx < input.size() && j - dy >= 0 && j - dy < input[i].size())
						{
							if (input[i + dy][j + dx] == '#' && input[i + dx + dy][j + dx - dy] == '#' && input[i + dx][j - dy] == '#')
							{
								res++;
							}
						}
					}
				}
			}
		}
	}
	return res;
}

int main()
{
	test();
	ifstream is("Day03.txt");
	input_t input = read_input(is);

	cout << "Day3 Answer1: " << solve1(input) << endl;
	cout << "Day3 Answer2: " << solve2(input) << endl;
}
void test()
{
	auto test1 = R"(#...#
.....
.....
.....
#...#)";
	auto test2 = R"(#.###
.##.#
##.##
.#.#.
.##.#)";
	auto test3 = R"(#...#..
.......
..#...#
.......
#...#..
.......
..#...#)";
	auto test4 = R"(#####
#####
#####
#####
#####)";

	auto is = stringstream(test1);
	auto input = read_input(is);
	cout << "Test1: " << solve1(input) << endl;

	is = stringstream(test2); input = read_input(is);
	cout << "Test2: " << solve1(input) << endl;

	is = stringstream(test3); input = read_input(is);
	cout << "Test3: " << solve1(input) << endl;

	is = stringstream(test4); input = read_input(is);
	cout << "Test4: " << solve1(input) << endl;

	auto test12 = R"(.#...
....#
.....
#....
...#.)";
	is = stringstream(test12); input = read_input(is);
	cout << "Test12: " << solve2(input) << endl;

	auto test22 = R"(..#..
.....
#...#
.....
..#..)";
	is = stringstream(test22); input = read_input(is);
	cout << "Test22: " << solve2(input) << endl;

	auto test32 = R"(..#....
....#..
.#....#
...#...
#....#.
..#....
....#..)";
	is = stringstream(test32); input = read_input(is);
	cout << "Test32: " << solve2(input) << endl;

	auto test42 = R"(#######
#######
#######
#######
#######
#######
#######)";
	is = stringstream(test42); input = read_input(is);
	cout << "Test42: " << solve2(input) << endl;
}
