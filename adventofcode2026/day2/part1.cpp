#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

// roygbv
// 012345
map<char, int> val = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5},
};
int S = val.size();

int distance_traveled(const string &line)
{
    int p = 0;
    for (int i = 0; i < line.length(); i++)
    {
        char c = line.at(i);
        // distance to next waypoint
        int d = (val[c] - (p % S) + S) % S;
        // if the same, next one
        if (d == 0)
            d = S;
        p += d;
    }
    return p;
}

int main()
{
    string line;
    int id;
    while (getline(cin, line))
    {
        int x = distance_traveled(line);
        cout << x << endl;
    }
}
