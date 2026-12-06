#include "../common.h"

struct processor
{
	virtual long long process(long long num) = 0;
	virtual processor* parse(const string& s) = 0;
};
struct appender : processor
{
	long long a;
	appender(long long n) : a(n) {}
	long long process(long long num) override
	{ 
		return num < 1000 ? num * 10 + a : num;
	}
	processor* parse(const string& s) override
	{
		smatch m;
		if (regex_match(s, m, regex(R"(\[(\d+)\])")))
		{ 
			return new appender(stoll(m[1].str()));
		}
		return nullptr;
	}
};
struct multiplier : processor
{
	long long m;
	multiplier(long long n) : m(n) {}
	long long process(long long num) override
	{ 
		long long res = num * m;
		return res < 10000 ? res : num;
	}
	processor* parse(const string& s) override
	{
		smatch m;
		if (regex_match(s, m, regex(R"(\[\*(\d+)\])")))
		{
			return new multiplier(stoll(m[1].str()));
		}
		return nullptr;
	}
};
struct divider : processor
{
	long long m;
	divider(long long n) : m(n) {}
	long long process(long long num) override
	{
		return num / m;
	}
	processor* parse(const string& s) override
	{
		smatch m;
		if (regex_match(s, m, regex(R"(\[\/(\d+)\])")))
		{
			return new divider(stoll(m[1].str()));
		}
		return nullptr;
	}
};
struct replacer : processor
{
	char a;
	char b;
	replacer(char a, char b) : a(a), b(b) {}
	long long process(long long num) override
	{
		string s = to_string(num);
		for (auto& c : s)
		{
			if (c == a)
				c = b;
		}
		return stoll(s);
	}
	processor* parse(const string& s) override
	{
		smatch m;
		if (regex_match(s, m, regex(R"(\[(\d)->(\d)\])")))
		{
			return new replacer(m[1].str()[0], m[2].str()[0]);
		}
		return nullptr;
	}
};
struct octp : processor
{
	octp() {}
	long long process(long long num) override
	{
		long long res = stoll(S(std::oct << num));
		return res < 10000 ? res : num;
	}
	processor* parse(const string& s) override
	{
		if (s == "[oct]")
		{
			return new octp();
		}
		return nullptr;
	}
};
struct bksp : processor
{
	bksp() {}
	long long process(long long num) override
	{
		return num / 10;
	}
	processor* parse(const string& s) override
	{
		if (s == "[bksp]")
		{
			return new bksp();
		}
		return nullptr;
	}
};
processor * create(const string& s) 
{ 
	static vector<processor*> processors = { new appender(0), new multiplier(0), new divider(0), new replacer('0','0'), new octp(), new bksp() };
	for (auto p : processors)
	{
		auto res = p->parse(s);
		if (res != nullptr)
			return res;
	}
	return nullptr;
}
typedef vector<processor*> input_t;
input_t read_input(istream& is) 
{
	input_t input;
	string line;
	getline(is, line);
	smatch m;
	while (regex_search(line, m, regex(R"((\[[^\]]+\]))")))
	{
		input.push_back(create(m[0].str()));
		line = m.suffix().str();
	}

	return input;
}
long long solve1(const input_t& input)
{
	set<long long> nums;
	nums.insert(0);
	for (auto p1 : input)
	{
		long long num = 0;
		num = p1->process(num);
		nums.insert(num);
		for (auto p2 : input)
		{
			long long num2 = p2->process(num);
			nums.insert(num2);
			for (auto p3 : input)
			{
				long long num3 = p3->process(num2);
				nums.insert(num3);
			}
		}
	}
	return accumulate(nums.begin(), nums.end(), 0LL, [](long long sum, long long num) { return sum + num; });
}
long long solve2(const input_t& input)
{
	set<long long> nums;
	map<processor*, set<long long>> clicked;
	nums.insert(0);
	bool stop = false;
	while (!stop)
	{
		stop = true;
		for (auto num : nums)
		{
			for (auto p : input)
			{
				if (clicked[p].find(num) != clicked[p].end())
					continue;
				long long num2 = p->process(num);
				if (num2 != num)
				{
					clicked[p].insert(num);
					nums.insert(num2);
					stop = false;
				}
			}
		}
	}
	return accumulate(nums.begin(), nums.end(), 0LL, [](long long sum, long long num) { return sum + num; });
}

int main()
{
	test();
	ifstream is("Day05.txt");
	input_t input = read_input(is);

	cout << "Day5 Answer1: " << solve1(input) << endl;
	cout << "Day5 Answer2: " << solve2(input) << endl;
}
void test()
{
	auto test1 = R"([9] [*9] [/2] [1->9] [oct] [bksp])";

	auto is = stringstream(test1);
	auto input = read_input(is);
	cout << "Test1: " << solve1(input) << endl;
	cout << "Test2: " << solve2(input) << endl;
}
