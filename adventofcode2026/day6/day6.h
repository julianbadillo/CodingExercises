#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

std::map<int, std::set<int>> parse_graph(std::vector<std::string> &lines);

std::vector<std::vector<int>> rebuild_grid(std::map<int, std::set<int>> &graph);