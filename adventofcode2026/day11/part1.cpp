#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include "day11.h"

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
    vector<Instruction> all_inst;
    for (auto &line : lines)
        all_inst.push_back(Instruction(line));

    long acc = 2026;
    for (auto &ins : all_inst)
        acc = ins.eval(acc);
    cout << "R " << acc << endl;
}
#endif