#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include "day8.h"

using namespace std;

#ifndef TESTING
int main()
{
    string line;
    vector<string> lines;
    while (getline(cin, line))
    {
        lines.push_back(line);
    }
    int start, end;
    string seed;
    parse_input(lines, seed, start, end);
    cout << "Params " << seed << " " << start << " " << end << endl;
    string pass = simulate_password(seed, start, end);
    cout << pass << endl;
}
#endif