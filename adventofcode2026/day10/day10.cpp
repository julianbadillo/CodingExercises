#include <iostream>
#include <string>
#include <vector>
#include <queue>
#include <map>
#include <math.h>
#include <set>
#include "day10.h"

using namespace std;

Region::Region(const vector<string> &lines, int start, int end)
{
    for (int i = start; i < end; i++)
    {
        grid.push_back(lines[i]);
        // find robots
        for (int c = 0; c < lines[i].size(); c++)
        {
            if (lines[i][c] == '@')
            {
                robots.push_back(Robot{i - start, c});
                grid[i - start][c] = '.'; // replace
            }
        }
    }
    R = grid.size();
    C = grid[0].size();
}

void Region::dfs()
{
    for (auto &robot : robots)
    {
        map<Coord, int> dist;
        queue<Coord> qu;
        Coord start{robot.r, robot.c};
        qu.push(start);
        dist[start] = 0;

        while (!qu.empty())
        {
            Coord &coord = qu.front();
            qu.pop();
            // cout << "Queue " << coord.r << "," << coord.c << endl;
            int d = dist[coord];
            for (auto &mov : MOV)
            {
                Coord coord2{coord.r + mov.r, coord.c + mov.c};
                // cout << " " << coord2.r << "," << coord2.c << endl;
                // out of bounds
                if (coord2.r < 0 || coord.r >= R || coord.c < 0 || coord.c >= C)
                    continue;
                // wall
                if (grid[coord2.r][coord2.c] == '#')
                    continue;
                // shelter
                if (grid[coord2.r][coord2.c] == 'S')
                {
                    dist[coord2] = d + 1;
                    dist_to_s.push_back(d + 1);
                    break;
                }

                // if not on the distance map
                auto ite = dist.find(coord2);
                if (ite == dist.end())
                {
                    dist[coord2] = d + 1;
                    qu.push(coord2);
                }
                // otherwise - already visited - no need to find smaller distance
                // naive BFS will find the closest distance by default in 2d with equal
                // steps
            }
        }
    }
}

/**
 * Moving all robots at the same time
 */
void Region::dfs_all_robots()
{
    // from all rob
    map<vector<Coord>, int> dist;
    vector<Coord> start;
    for (auto &robot : robots)
        start.push_back(Coord{robot.r, robot.c});
    // for (auto &coord : start)
    //          cout << coord.r << "," << coord.c << " ";
    //     cout << "--" << endl;
    queue<vector<Coord>> qu;
    qu.push(start);
    dist[start] = 0;
    while (!qu.empty())
    {
        
        vector<Coord> coords = vector<Coord>(qu.front());
        qu.pop();
        // cout << "Queue " << coords.size() << endl;
        // for (auto &coord : coords)
        //      cout << coord.r << "," << coord.c << " ";
        // cout << "--" << endl;
        int d = dist[coords];
        for (auto &mov : MOV)
        {
            vector<Coord> coords2;
            bool any_can_move = false;
            for (auto &coord : coords)
            {
                Coord coord2{coord.r + mov.r, coord.c + mov.c};
                // cout << " " << coord2.r << "," << coord2.c << endl;
                // out of bounds
                if (coord2.r < 0 || coord.r >= R || coord.c < 0 || coord.c >= C)
                {
                    // don't move, just same position
                    coords2.push_back(coord);
                    continue;
                }
                // wall
                if (grid[coord2.r][coord2.c] == '#')
                {
                    // don't move, just same position
                    coords2.push_back(coord);
                    continue;
                }
                coords2.push_back(coord2);
                any_can_move = true;
            }
            // if all shelter - finish
            bool all_shelter = true;
            for (auto &coord2 : coords2)
                all_shelter &= grid[coord2.r][coord2.c] == 'S';
            if (all_shelter)
            {
                total_dist = d + 1;
                return;
            }
            // if none can move, ignore
            if (!any_can_move)
                continue;
            // already visited - no need to find smaller distance
            // naive BFS will find the closest distance by default in 2d with equal
            // steps
            auto ite = dist.find(coords2);
            if (ite != dist.end())
                continue;
            // put in the queue
            dist[coords2] = d + 1;
            qu.push(coords2);
        }
    }
}

vector<Region> parse_input(const vector<string> &lines)
{
    vector<Region> regions;
    int start = 0;
    int end = 0;
    for (int i = 0; i <= lines.size(); i++)
    {
        if (i == lines.size() || lines[i] == "")
        {
            end = i;
            regions.push_back(Region(lines, start, end));
            start = i + 1;
        }
    }
    return regions;
}
