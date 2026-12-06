#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "day6.h"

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
    auto graph = parse_graph(lines);
    cout << graph.size() << endl;
    auto grid = rebuild_grid(graph);
}
#endif