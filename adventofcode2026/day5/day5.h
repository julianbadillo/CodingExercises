#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

std::string apply_operation(const std::string &current, const std::string &op);

std::string apply_operation_round(const std::string &current, const std::string &op);

std::string dec_to_oct(const std::string &current);

int apply_ops(const std::vector<std::string> &ops);

bool next_combination(std::vector<int> &comb, int n);

int all_combinations(const std::string &line);

long bfs_combinations(const std::string &line);
