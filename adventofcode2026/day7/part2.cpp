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
    map<string, Instruction> graph = build_instructions(lines);
    for (auto kv: graph)
        eval_dfs(graph, kv.first);
}
#endif