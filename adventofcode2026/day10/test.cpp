#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <regex>
#include <vector>
#include "../doctest.h"
#include "day10.h" // or the functions moved out of part1.cpp

using namespace std;

TEST_CASE("Test map of coords")
{
    vector<Coord> coord{Coord{12, 13}, Coord{1, 32}, Coord{32, 53}};
    vector<Coord> coord2{Coord{12, 13}, Coord{1, 32}, Coord{32, 53}};
    map<vector<Coord>, int> d;
    vector<Coord> coord3;
    coord3.push_back(Coord{12, 13});
    coord3.push_back(Coord{1, 32});
    coord3.push_back(Coord{32, 53});
    d[coord] = 132;
    CHECK(d[coord2] == 132);
    CHECK(d[coord3] == 132);
    CHECK(d.find(coord3) != d.end());
}

