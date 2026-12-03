#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

int count_squares(vector<string> &lines)
{
    int r = lines.size();
    int c = lines[0].length();
    int sq = 0;
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            for (int l = 1; l < r - i && l < c - j; l++)
            {
                if (lines[i][j] == '#' &&
                    lines[i + l][j] == '#' &&
                    lines[i][j + l] == '#' &&
                    lines[i + l][j + l] == '#')
                {
                    sq++;
                }
            }
        }
    }
    return sq;
}

int main()
{
    string line;
    vector<string> lines;
    while (getline(cin, line))
    {
        lines.push_back(line);
    }
    // for (auto l : lines)
    // {
    //     cout << l << endl;
    // }
    int sq = count_squares(lines);
    cout << sq << endl;
}
