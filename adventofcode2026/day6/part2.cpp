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
    cout << "size = " << graph.size() << endl;
    auto grid = rebuild_grid(graph);
    int R = grid.size();
    int C = grid[0].size();



    cout << "R x C = " << R << " x " << C << endl;
    match_coords(grid);
    
}
#endif