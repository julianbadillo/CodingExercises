#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

bool second_gt(const pair<int, int> &p1, const pair<int, int> &p2)
{
    // order by second element / descendant
    return (p1.second > p2.second);
}

vector<pair<int, int>> sorted_vec(const map<int, int> &counts)
{
    // copy into a vector of pairs
    vector<pair<int, int>> pairs;
    for (auto itr : counts)
    {
        pairs.push_back(itr);
    }
    // sort using the second element of the pair
    sort(pairs.begin(), pairs.end(), second_gt);
    return pairs;
}

int main()
{
    string line;
    map<int, int> counts;
    int id;
    while (getline(cin, line))
    {
        id = stoi(line);
        counts[id] = counts[id] + 1;
    }
    // for (auto entry : counts)
    // {
    //     cout << entry.first << ":" << entry.second << endl;
    // }
    // sort by value
    auto pairs = sorted_vec(counts);
    // for (auto e2 : pairs)
    // {
    //     cout << e2.first << ":" << e2.second << endl;
    // }
    int res = pairs[0].first * pairs[1].first * pairs[2].first;
    cout << "part 1:" << endl;
    cout << res << endl;
    res = pairs[pairs.size() - 1].first * pairs[pairs.size() - 2].first * pairs[pairs.size() - 3].first;
    cout << "part 2:" << endl;
    cout << res << endl;
}
