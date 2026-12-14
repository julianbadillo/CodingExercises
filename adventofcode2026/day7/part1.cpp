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
    eval_dfs(graph, "SHOVEL");
    auto &end = graph["SHOVEL"];
    cout << "Res=" << end.value.toString() << endl;
}
#endif