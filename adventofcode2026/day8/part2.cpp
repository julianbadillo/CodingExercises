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
    long lstart = start + 100000000000000;
    // long lstart = start;
    cout << "Params " << seed << " " << lstart << " " << end << endl;
    string pass = simulate_password_long(seed, lstart, end);
    cout << pass << endl;
}
#endif