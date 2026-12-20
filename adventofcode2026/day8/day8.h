#include <string>
#include <vector>

void parse_input(const std::vector<std::string> &lines, std::string &seed, int &start, int &length);

std::string simulate_password(const std::string &seed, int start, int length);

void simulate_password_size(const std::string &seed, long start, int length);

std::string simulate_password_long(const std::string &seed, long start, int length);