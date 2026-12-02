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

vector<int> get_counts(const string &line)
{
    vector<int> counts(S, 0);
    for (int i = 0; i < line.length(); i++)
    {
        char c = line.at(i);
        counts[val[c]]++;
    }
    return counts;
}

int best_hop(int p, vector<int> &counts) // the & is needed so the vector is not copied, but can be changed
{
    int v = p % S; // best hop is to jump to the next same code (distance = 6)
    for (int i = 0; i < S; i++)
    {
        // find the best one
        if (counts[v] > 0)
        {
            counts[v]--;
            int d = (v - (p % S) + S) % S;
            if (d == 0)
                d = S;
            return d;
        }
        v = (v - 1 + S) % S;
    }
    return 0;
}

int max_distance(const string &line)
{
    int p = 0;
    vector<int> counts = get_counts(line);
    while (true)
    {
        int d = best_hop(p, counts);
        // cout << d << endl;
        if (d == 0)
            break;
        p += d;
    }
    return p;
}

int main()
{
    string line;
    while (getline(cin, line))
    {
        int x = max_distance(line);
        cout << x << endl;
    }
}
