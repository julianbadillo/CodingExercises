#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>

using namespace std;

struct P
{
    int r;
    int c;
};

int count_squares(vector<string> &lines)
{
    int r = lines.size();
    int c = lines[0].length();
    int sq = 0;
    for (int i = 0; i < r; i++)
    {
        for (int j = 0; j < c; j++)
        {
            for (int l = 1; l < r && l < c; l++)
            {
                // get the side vector
                P v = {0, l};
                while (v.c > 0)
                {
                    P p[4];
                    // four points of the square
                    p[0] = {i, j};
                    p[1] = {p[0].r + v.r, p[0].c + v.c};
                    p[2] = {p[1].r + v.c, p[1].c - v.r};
                    p[3] = {p[2].r - v.r, p[2].c - v.c};
                    bool out = false;
                    bool square = true;
                    for (auto x : p)
                    {
                        // out of bounds
                        if (x.r < 0 || x.r >= r || x.c < 0 || x.c >= c)
                        {
                            out = true;
                            break;
                        }
                        // not #
                        if (lines[x.r][x.c] != '#'){
                            square = false;
                            break;
                        }
                    }
                    if (!out && square) {
                        sq++;
                    }
                    v.c--;
                    v.r++;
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
