#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <regex>
#include "../doctest.h"
#include "day6.h" // or the functions moved out of part1.cpp

using namespace std;

TEST_CASE("string_split")
{
    string x = "this,is,a,string";
    stringstream ss(x);
    string w;
    getline(ss, w, ',');
    CHECK(w == "this");
    getline(ss, w, ',');
    CHECK(w == "is");
    getline(ss, w, ',');
    CHECK(w == "a");
    getline(ss, w, ',');
    CHECK(w == "string");
    CHECK(!ss.good());
    string line = "7-8";
    int n1 = stoi(line.substr(0, line.find("-")));
    CHECK(n1 == 7);
}

TEST_CASE("copy sets")
{
    set s1 = {1, 2, 3};
    set s2 = set(s1);
    CHECK(s1.size() == 3);
    CHECK(s2.size() == 3);
    CHECK(s1 == s2);
    s2.erase(3);
    CHECK(s1.size() == 3);
    CHECK(s2.size() == 2);
    CHECK(s1 != s2);
}

TEST_CASE("set intersection")
{
    set<int> s1 = {1, 2, 3};
    set<int> s2 = {3, 4, 5};
    vector<int> v;
    set_intersection(s1.begin(), s1.end(), s2.begin(), s2.end(), back_inserter(v));
    CHECK(v.size() == 1);
    CHECK(v[0] == 3);
}

TEST_CASE("set operator overload")
{
    set<int> s1 = {1, 2, 3};
    set<int> s2 = {3, 4, 5};
    set<int> s3 = s1 && s2;
    CHECK(s3.size() == 1);
    CHECK(*s3.begin() == 3);
    set<int> s4 = s1 || s2;
    CHECK(s4.size() == 5);
}