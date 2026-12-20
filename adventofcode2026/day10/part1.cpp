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
        reg.dfs();
        int dt = 0;
        for (auto d : reg.dist_to_s)
        {
            cout << "  ds = " << d << endl;
            dt += d;
        }
        cout << "Region total " << dt << endl;
        t *= dt;
    }
    cout << "Grand total " << t << endl;
}
#endif