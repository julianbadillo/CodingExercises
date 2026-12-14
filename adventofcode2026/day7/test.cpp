#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <regex>
#include "../doctest.h"
#include "day7.h" // or the functions moved out of part1.cpp

using namespace std;

TEST_CASE("Coords")
{
    Coord coord(12, 13);
    CHECK(coord.x == 12);
    CHECK(coord.y == 13);
}

TEST_CASE("test_instruction at")
{
    Instruction i1("A is at 10606,13707");
    CHECK(i1.id == "A");
    CHECK(i1.op == AT);
    CHECK(i1.eval == true);
    CHECK(i1.value.x == 10606);
    CHECK(i1.value.y == 13707);
}
TEST_CASE("test_instruction from")
{
    regex r1(R"((\w+) is \+?(-?\d+),\+?(-?\d+) from (\w+))");
    smatch m1;
    string s("B is +17,-161 from A");
    CHECK(regex_match(s, r1) == true);
    CHECK(regex_search(s, m1, r1) == true);
    Instruction i1("B is +17,-161 from A");
    CHECK(i1.id == "B");
    CHECK(i1.op == FROM);
    CHECK(i1.eval == false);
    CHECK(i1.move.x == 17);
    CHECK(i1.move.y == -161);
    CHECK(i1.deps.size() == 1);
    CHECK(i1.deps[0] == "A");
}

TEST_CASE("test_instruction between")
{
    Instruction i1("SHOVEL is between F and C");
    CHECK(i1.id == "SHOVEL");
    CHECK(i1.op == BETWEEN);
    CHECK(i1.eval == false);
    CHECK(i1.deps == vector<string>{"F", "C"});
}

TEST_CASE("test build_instructions")
{
    vector<string> lines = {
        "A is at 10606,13707",
        "B is +17,-161 from A",
        "C is -91,+60 from D",
        "E is at 10379,13888",
        "G is +0,-0 from H",
        "SHOVEL is between F and C",
        "F is at 9960,13817",
        "D is between E and B",
    };
    auto all_inst = build_instructions(lines);
    CHECK(all_inst.size() == 8);
}

TEST_CASE("test eval_exp")
{
    vector<string> lines = {
        "A is at 10606,13707",
        "B is +17,-161 from A",
        "C is -91,+60 from D",
        "E is at 10379,13888",
        "G is +0,-0 from H",
        "SHOVEL is between F and C",
        "F is at 9960,13817",
        "D is between E and B",
    };
    map<string, Instruction> all_inst = build_instructions(lines);

    Instruction &b = all_inst["B"];
    b.eval_exp(all_inst);
    CHECK(b.eval);
    CHECK(b.value.x == 10623);
    CHECK(b.value.y == 13546);

    Instruction &d = all_inst["D"];
    d.eval_exp(all_inst);
    CHECK(d.eval);
    CHECK(d.value.x == 10501);
    CHECK(d.value.y == 13717);
}

TEST_CASE("test eval_dfs")
{
    vector<string> lines = {
        "A is at 10606,13707",
        "B is +17,-161 from A",
        "C is -91,+60 from D",
        "E is at 10379,13888",
        "G is +0,-0 from H",
        "SHOVEL is between F and C",
        "F is at 9960,13817",
        "D is between E and B",
    };
    map<string, Instruction> all_inst = build_instructions(lines);

    eval_dfs(all_inst, "B");
    Instruction &b = all_inst["B"];
    CHECK(b.eval);
    CHECK(b.value.x == 10623);
    CHECK(b.value.y == 13546);

    eval_dfs(all_inst, "D");
    Instruction &d = all_inst["D"];
    CHECK(d.eval);
    CHECK(d.value.x == 10501);
    CHECK(d.value.y == 13717);
}

TEST_CASE("test unexisting")
{
    vector<string> lines = {
        "A is at 10606,13707",
        "B is +17,-161 from A",
        "C is -91,+60 from D",
        "E is at 10379,13888",
        "G is +0,-0 from H",
        "SHOVEL is between F and C",
        "F is at 9960,13817",
        "D is between E and B",
    };
    map<string, Instruction> all_inst = build_instructions(lines);
    // creates a default object
    auto ite = all_inst.find("X");
    CHECK(ite == all_inst.end());
}