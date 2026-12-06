#include "../common.h"

struct conn_t
{
	int n;
	vector<int> c;
};
typedef vector<conn_t> input_t;
input_t read_input(istream& is)
{
	input_t input;
	string line;
	while (getline(is, line) && !line.empty())
	{
		conn_t c;
		smatch m;
		if (regex_search(line, m, regex(R"((\d+)-)")))
		{
			c.n = stoi(m[1].str());
			line = m.suffix().str();
		}
		while (regex_search(line, m, regex(R"((\d+),?)")))
		{
			c.c.push_back(stoi(m[1].str()));
			line = m.suffix().str();
		}
		input.push_back(c);
	}
	return input;
}
struct grid_node_t
{
	int n;
	set<int> c;
};
typedef vector<vector<grid_node_t>> grid_t;
vector<point> get_n(grid_t& grid, int x, int y)
{
	vector<point> res;
	if (y > 0 && grid[y - 1][x].n != -1)
		res.push_back({x, y - 1});
	if (x > 0 && grid[y][x - 1].n != -1)
		res.push_back({x - 1, y});
	if (y < grid.size() - 1 && grid[y + 1][x].n != -1)
		res.push_back({x, y + 1});
	if (x < grid[y].size() - 1 && grid[y][x + 1].n != -1)
		res.push_back({x + 1, y});
	return res;
}
point find_p(grid_t& grid, int n)
{
	for (int y = 0; y < grid.size(); ++y)
	{
		for (int x = 0; x < grid[y].size(); ++x)
		{
			if (grid[y][x].n == n)
				return { x, y };
		}
	}
	return { -1, -1 };
}
typedef map<int, set<int>> graph_t;
void set_corner(grid_t& grid, graph_t& graph, int n, int n1, int n2)
{
	grid[0][0] = grid_node_t{ n };
	grid[0][1] = grid_node_t{ n1, graph[n1] };
	grid[0][1].c.erase(n);
	grid[1][0] = grid_node_t{ n2, graph[n2] };
	grid[1][0].c.erase(n);
}
void fill_grid(grid_t& grid, graph_t& graph)
{
	while (r::find_if(grid, [](auto& row) { return r::find_if(row, [](auto& c) { return c.n == -1; }) != row.end(); }) != grid.end())
	{
		for (int y = 0; y < grid.size(); ++y)
		{
			for (int x = 0; x < grid[y].size(); ++x)
			{
				if (grid[y][x].n == -1)
				{
					auto nb = get_n(grid, x, y);
					if (nb.size() >= 2)
					{
						set<int> intersection = grid[nb[0].y][nb[0].x].c;
						for (auto it = nb.begin(); it != nb.end(); ++it)
						{
							set<int> tmp;
							r::set_intersection(intersection, grid[it->y][it->x].c, inserter(tmp, tmp.begin()));
							intersection = tmp;
						}
						if (intersection.size() == 1)
						{
							int n = *intersection.begin();
							grid[y][x] = { n, graph[n] };
							for (auto it = nb.begin(); it != nb.end(); ++it)
							{
								grid[it->y][it->x].c.erase(n);
								grid[y][x].c.erase(grid[it->y][it->x].n);
							}
						}
					}
					else if (nb.size() == 1)
					{
						auto& n = grid[nb[0].y][nb[0].x];
						if (n.c.size() == 1)
						{
							grid[y][x] = { *n.c.begin(), graph[*n.c.begin()] };
							grid[y][x].c.erase(n.n);
							n.c.clear();
						}
					}
				}
			}
		}
	}
}
grid_t build_grid(graph_t& graph, int n, int n1, int n2)
{
	int snum = (int)sqrt(graph.size());
	grid_t grid(snum, vector<grid_node_t>(snum, { -1 }));
	set_corner(grid, graph, n, n1, n2);
	fill_grid(grid, graph);
	return grid;
}
grid_t build_grid(const input_t& input)
{
	graph_t graph;
	for (auto c : input)
	{
		for (auto n : c.c)
		{
			graph[c.n].insert(n);
			graph[n].insert(c.n);
		}
	}
	auto corner = find_if(graph.begin(), graph.end(), [](const pair<int, set<int>>& p) { return p.second.size() == 2; });
	return build_grid(graph, corner->first, *corner->second.begin(), *corner->second.rbegin());
}
vector<grid_t> all_grids(const input_t& input)
{
	vector<grid_t> res;
	graph_t graph;
	for (auto c : input)
	{
		for (auto n : c.c)
		{
			graph[c.n].insert(n);
			graph[n].insert(c.n);
		}
	}
	for (auto& corner : graph)
	{
		if (corner.second.size() == 2)
		{
			auto n = corner.first;
			auto n1 = *corner.second.begin();
			auto n2 = *corner.second.rbegin();
			res.push_back(build_grid(graph, n, n1, n2));
			res.push_back(build_grid(graph, n, n2, n1));
		}
	}
	return res;
}
int solve1(const input_t& input)
{
	auto grid = build_grid(input);
	return grid[grid.size() / 2][grid[grid.size() / 2].size() / 2].n;
}

point solve2(const input_t& input, int n, vector<point>& refs)
{
	point r1 = refs[0];
	point r2 = refs[1];
	point r3 = refs[2];
	auto grids = all_grids(input);
	for (auto& grid : grids)
	{
		for (int y = 0; y < grid.size(); ++y)
		{
			for (int x = 0; x < grid[y].size(); ++x)
			{
				point n1 = find_p(grid, 1);
				point n2 = find_p(grid, 2);
				point n3 = find_p(grid, 3);
				if (n1.x - n2.x == r1.x - r2.x && n1.y - n2.y == r1.y - r2.y
					&& n1.x - n3.x == r1.x - r3.x && n1.y - n3.y == r1.y - r3.y
					&& n2.x - n3.x == r2.x - r3.x && n2.y - n3.y == r2.y - r3.y)
				{
					point p = find_p(grid, n);
					return { p.x + r1.x - n1.x, p.y + r1.y - n1.y };
				}
			}
		}
	}

	return { -1, -1 };
}

int main()
{
	test();
	ifstream is("Day06.txt");
	auto input = read_input(is);
	cout << "Day6 Answer1: " << solve1(input) << endl;
	vector<point> refs = { {47,30}, {29,59}, {56,35} };
	cout << "Day6 Answer2: " << solve2(input, 2026, refs) << endl;
}
void test()
{
	auto test1 = R"(7-8
6-9,8
1-4,6
5-7,6,2
9-2,4
3-1
8-3)";

	auto is = stringstream(test1);
	auto input = read_input(is);
	cout << "Test1: " << solve1(input) << endl;
	vector<point> refs = { {11,20}, {10,22}, {12,20} };
	cout << "Test2: " << solve2(input, 7, refs) << endl;
}
