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
