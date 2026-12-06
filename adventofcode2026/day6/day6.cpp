#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <regex>
#include <queue>

using namespace std;

map<int, set<int>> parse_graph(vector<string> &lines)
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
    for (auto entry : graph)
    {
        cout << entry.first << "->";
        for (auto e : entry.second)
            cout << e << ",";
        cout << endl;
    }
    return graph;
}

vector<vector<int>> rebuild_grid(map<int, set<int>> &graph)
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
        for (auto n : graph[grid[0][grid[0].size() - 1]])
        {
            // cout << " n = " << n << " size = " << graph[n].size() << endl;
            // discard center nodes
            if (graph[n].size() > 3) continue;
            // discard previous node
            if (grid[0].size() > 1 && n == grid[0][grid[0].size() - 2]) continue;
            next = n;
            grid[0].push_back(next);
            goon = graph[n].size() > 2;
            // for (auto x : grid[0])
            //     cout << x << " ";
            // cout << endl;
            break;
        }
        
    }
    cout << "grid" << endl;
    for (auto l : grid) {
        for (auto x : l) {
            cout << x << " ";
        }
        cout << endl;
    }
    return grid;
}