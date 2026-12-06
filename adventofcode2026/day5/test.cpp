#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <regex>
#include "../doctest.h"
#include "day5.h" // or the functions moved out of part1.cpp

using namespace std;

TEST_CASE("test_regex")
{

    regex m("\\d+");
    CHECK(regex_match("1323445", m));
    regex m2("\\[\\d+\\]");
    CHECK(regex_match("[1323445]", m2));
    regex m3(R"(\[\d+\])");
    CHECK(regex_match("[1323445]", m3));
    regex m4(R"(\[/(\d+)\])");
    CHECK(regex_match("[/1323445]", m4));

    smatch mat;
    string input = "[/1323445]";
    regex_search(input, mat, m4);
    CHECK(mat.size() == 2);
    CHECK(mat[0] == "[/1323445]");
    CHECK(mat[1] == "1323445");
}

TEST_CASE("test_replace")
{
    string x = "1234123412";
    replace(x.begin(), x.end(), '1', '5');
    CHECK(x == "5234523452");
    string x2 = "1234123412";
    replace(x2.begin(), x2.end(), "1"[0], "5"[0]);
    CHECK(x2 == "5234523452");
}

TEST_CASE("dec_to_oct")
{
    CHECK(dec_to_oct("123") == "173");
    CHECK(dec_to_oct("173") == "255");
}

TEST_CASE("apply_ops")
{
    vector<string> ops = {"[9]", "[oct]", "[bksp]"};
    CHECK(apply_ops(ops) == 1);
    ops = {"[9]", "[/2]", "[/2]"};
    CHECK(apply_ops(ops) == 2);
    ops = {"[9]", "[/2]", "[*9]"};
    CHECK(apply_ops(ops) == 36);
    ops = {"[9]", "[*9]", "[1->9]"};
    CHECK(apply_ops(ops) == 89);
}

TEST_CASE("next_combination")
{
    vector<int> x = {0, 0, 0};
    CHECK(next_combination(x, 3));
    CHECK(x == vector<int>{1, 0, 0});
    CHECK(next_combination(x, 3));
    CHECK(x == vector<int>{2, 0, 0});
    CHECK(next_combination(x, 3));
    CHECK(x == vector<int>{0, 1, 0});
    x = {2, 2, 2};
    CHECK(!next_combination(x, 3));
    
}

TEST_CASE("string_split")
{
    string x = "this is a string";
    stringstream ss(x);
    string w;
    ss >> w;
    CHECK(w == "this");
    ss >> w;
    CHECK(w == "is");
    ss >> w;
    CHECK(w == "a");
    ss >> w;
    CHECK(w == "string");
}

TEST_CASE("apply_operation_round"){
    CHECK(apply_operation_round("4096", "[*2]") == "8192");
    CHECK(apply_operation_round("8192", "[*2]") == "8192");
}