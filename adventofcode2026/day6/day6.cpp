#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <regex>
#include <queue>
#include <sstream>
#include "day6.h"

using namespace std;

map<int, set<int>> parse_graph(const vector<string> &lines)
{

    map<int, set<int>> graph;
    for (auto line : lines)
    {
        int n1 = stoi(line.substr(0, line.find("-")));
        stringstream ss(line.substr(line.find("-") + 1));
        string w;
        while (ss.good())
        {
            getline(ss, w, ',');
            int n2 = stoi(w);
            // add both links
            if (graph.count(n1) == 0)
                graph[n1] = set<int>();
            if (graph.count(n2) == 0)
                graph[n2] = set<int>();
            graph[n1].insert(n2);
            graph[n2].insert(n1);
        }
    }
    // for (auto entry : graph)
    // {
    //     cout << entry.first << "->";
    //     for (auto e : entry.second)
    //         cout << e << ",";
    //     cout << endl;
    // }
    return graph;
}

vector<vector<int>> rebuild_grid(const map<int, set<int>> &graph)
{
    vector<vector<int>> grid;

    // first line, find any corner
    int corner;

    for (auto e : graph)
    {
        if (e.second.size() == 2)
        {
            corner = e.first;
            break;
        }
    }

    grid.push_back(vector<int>());
    grid[0].push_back(corner);

    int next;
    // first line, follow the edges
    bool goon = true;
    int i = 0;
    while (goon && i < 5)
    {
        goon = false;
        for (auto node : graph.at(grid[0][grid[0].size() - 1]))
        {
            // cout << " n = " << n << " size = " << graph[n].size() << endl;
            // discard center nodes
            if (graph.at(node).size() > 3)
                continue;
            // discard previous node
            if (grid[0].size() > 1 && node == grid[0][grid[0].size() - 2])
                continue;
            next = node;
            grid[0].push_back(next);
            goon = graph.at(node).size() > 2;
            // for (auto x : grid[0])
            //     cout << x << " ";
            // cout << endl;
            break;
        }
    }
    // following rows
    int C = grid[0].size();
    // cout << "C = " << C << endl;
    for (int r = 1; (r + 1) * C <= graph.size(); r++)
    {
        // cout << "Row " << r << endl;
        grid.push_back(vector<int>());
        // first node has to be previous, excluding the one on the left
        int top = grid[r - 1][0];
        // cout << " top = " << top << endl;
        auto nodes = set<int>(graph.at(top));
        // remove top-top
        if (r > 1)
        {
            int top_top = grid[r - 2][0];
            // cout << " top_top = " << top_top << endl;
            nodes.erase(top_top);
        }
        // remove top-right
        int top_right = grid[r - 1][1];
        // cout << " top_right = " << top_right << endl;
        nodes.erase(top_right);
        if (nodes.size() != 1)
            cout << "ERROR first" << endl;
        int node = *nodes.begin();
        // cout << " node = " << node << endl;
        grid[r].push_back(node);

        for (int c = 1; c < C; c++)
        {
            // cout << "  c = " << c << endl;
            // next nodes - have to be intersection of top and left
            int top = grid[r - 1][c];
            // cout << "   top = " << top << endl;
            int left = grid[r][c - 1];
            // cout << "   left = " << left << endl;
            set<int> inter = graph.at(top) && graph.at(left);
            int top_left = grid[r - 1][c - 1];
            // cout << "   top_left = " << left << endl;
            inter.erase(top_left);
            if (inter.size() != 1)
                cout << "ERROR line" << endl;
            grid[r].push_back(*inter.begin());
        }
    }
    // cout << "grid" << endl;
    // for (auto l : grid)
    // {
    //     for (auto x : l)
    //     {
    //         cout << x << " ";
    //     }
    //     cout << endl;
    // }
    return grid;
}

Coord find_node(const vector<vector<int>> &grid, int node)
{
    int R = grid.size();
    int C = grid[0].size();

    for (int r = 0; r < R; r++)
    {
        for (int c = 0; c < C; c++)
        {
            if (grid[r][c] == node)
                return Coord{r, c};
        }
    }
    return Coord{-1, -1};
}

void transform_r(vector<Coord> &coords, int f, int d)
{
    for (auto &coord : coords)
        coord.r = coord.r * f + d;
}

void transform_c(vector<Coord> &coords, int f, int d)
{
    for (auto &coord : coords)
        coord.c = coord.c * f + d;
}

void match_coords(const vector<vector<int>> &grid)
{

    vector<Coord> coords;
    for (int i = 1; i <= 3; i++)
        coords.push_back(find_node(grid, i));
    coords.push_back(find_node(grid, 2026));

    transform_r(coords, -1, 60);
    transform_c(coords, 1, 26);

    vector<Coord> expected = {
        {47, 30},
        {29, 59},
        {56, 35},
    };

    for (int i = 0; i < expected.size(); i++)
        cout << "Expected = [" << expected[i].toString() << "] actual = [" << coords[i].toString() << "]" << endl;
    cout << " 2026 " << coords[coords.size() - 1].toString() << endl;
}
