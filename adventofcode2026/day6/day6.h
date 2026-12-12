#pragma once
#include <ostream>
#include <sstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <iterator>

// Operator overload
// https://stackoverflow.com/questions/495021/why-can-templates-only-be-implemented-in-the-header-file
template <class T, class CMP = std::less<T>, class ALLOC = std::allocator<T>>
std::set<T, CMP, ALLOC> operator&&(
    const std::set<T, CMP, ALLOC> &s1, const std::set<T, CMP, ALLOC> &s2)
{
  std::set<T, CMP, ALLOC> s;
  std::set_intersection(s1.begin(), s1.end(), s2.begin(), s2.end(),
                        std::inserter(s, s.begin()));
  return s;
}

template <class T, class CMP = std::less<T>, class ALLOC = std::allocator<T>>
std::set<T, CMP, ALLOC> operator||(
    const std::set<T, CMP, ALLOC> &s1, const std::set<T, CMP, ALLOC> &s2)
{
  std::set<T, CMP, ALLOC> s;
  std::set_union(s1.begin(), s1.end(), s2.begin(), s2.end(),
                 std::inserter(s, s.begin()));
  return s;
}

std::map<int, std::set<int>> parse_graph(const std::vector<std::string> &lines);

std::vector<std::vector<int>> rebuild_grid(const std::map<int, std::set<int>> &graph);

struct Coord
{
  int r;
  int c;
  std::string toString() const;
};

inline std::ostream &operator<<(std::ostream &os, const Coord &c)
{
  return (os << "[" << c.r << ", " << c.c << "]");
}

inline std::string Coord::toString() const
{
  std::stringstream ss;
  ss << (*this);
  return ss.str();
}

Coord find_node(const std::vector<std::vector<int>> &grid, int node);

void match_coords(const std::vector<std::vector<int>> &grid);
