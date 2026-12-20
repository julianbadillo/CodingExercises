#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include "day7.h"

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
    map<string, Var> all_vars = build_vars_graph(lines);
    eval_all_bfs(all_vars);
    // print all
    for (auto &kv : all_vars)
    {
        cout << kv.second.toString() << " " << kv.second.edges.size() << endl;
    }
}
#endif