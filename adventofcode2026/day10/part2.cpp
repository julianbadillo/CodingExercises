#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "day10.h"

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
    vector<Region> regions = parse_input(lines);
    cout << "Regions = " << regions.size() << endl;
    long t = 1;
    for (auto &reg : regions)
    {
        cout << " Robots " << reg.robots.size() << endl;
        cout << " Size " << reg.R << " X " << reg.C << endl;
        reg.dfs_all_robots();
        cout << "Region total " << reg.total_dist << endl;
        t *= reg.total_dist;
    }
    cout << "Grand total " << t << endl;
}
#endif