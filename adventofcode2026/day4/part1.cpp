#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "day1.h"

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
    int s = 0;
    for (auto l : lines)
    {
        int x = all_sequences(l);
        cout << l << " = "<< x << endl;
        s += x;
    }
    cout << "total = " << s << endl;
    cout << "size = " << lines.size() << endl;
}
#endif