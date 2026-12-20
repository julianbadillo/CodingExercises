#include <string>
#include <vector>

void parse_input(const std::vector<std::string> &lines, std::string &seed, int &start, int &length);

std::string simulate_password(const std::string &seed, int start, int length);