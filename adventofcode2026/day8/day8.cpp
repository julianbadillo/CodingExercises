#include <string>
#include <iostream>
#include <algorithm>
#include <regex>
#include <queue>
#include <vector>
#include <set>
#include "day8.h"

using namespace std;

void parse_input(const vector<string> &lines, string &seed, int &start, int &length)
{
    seed = lines[0].substr(6);
    start = stoi(lines[1].substr(16));
    length = stoi(lines[2].substr(17));
}

string simulate_password(const string &seed, int start, int length)
{

    string s = string(seed);
    int n = 1;
    while (s.size() < start + length)
    {
        string s2 = s.substr(n - 1, n);
        reverse(s2.begin(), s2.end());
        s += s2;
        n++;
    }
    return s.substr(start - 1, length);
}