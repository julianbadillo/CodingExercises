#include <string>
#include <vector>

class Robot
{
public:
    int r;
    int c;
};

class Coord
{
public:
    int r;
    int c;
    bool operator==(const Coord &other) const
    {
        return (r == other.r && c == other.c);
    }
    bool operator<(const Coord &other) const
    {
        if (r != other.r)
            return r < other.r;
        return c < other.c;
    }
};

const std::vector<Coord> MOV {
    Coord{0, 1},
    Coord{-1, 0},
    Coord{0, -1},
    Coord{1, 0},
};

class Region
{
public:
    int R;
    int C;
    std::vector<Robot> robots;
    std::vector<std::string> grid;
    std::vector<int> dist_to_s;
    int total_dist;
    Region(const std::vector<std::string> &lines, int start, int end);
    void dfs();
    void dfs_all_robots();
};

std::vector<Region> parse_input(const std::vector<std::string> &lines);
