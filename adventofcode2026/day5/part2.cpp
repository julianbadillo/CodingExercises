#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "day5.h"

using namespace std;

#ifndef TESTING
int main()
{
    string line;
    getline(cin, line);
    long x = bfs_combinations(line);
    cout << "res = " << x << endl;
}
#endif