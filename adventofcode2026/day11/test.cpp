#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include <regex>
#include <vector>
#include "../doctest.h"
#include "day11.h" // or the functions moved out of part1.cpp

using namespace std;

TEST_CASE("Test Instructions")
{
    Instruction i1("acc = acc + 807408153");
    CHECK(i1.a == 807408153);
    CHECK(i1.op == PLUS);
    CHECK(i1.cond == false);
    Instruction i2("acc = acc + 733175057155 if acc > -6450438882502");
    CHECK(i2.a == 733175057155);
    CHECK(i2.op == PLUS);
    CHECK(i2.cond == true);
    CHECK(i2.comp == GT);
    CHECK(i2.b == -6450438882502);
    Instruction i3("acc = 9191680340600 - acc");
    CHECK(i3.op == MINUS);
    CHECK(i3.cond == false);
    Instruction i4("acc = 2735444621535 - acc if acc > 1360464549829");
    CHECK(i4.op == MINUS);
    CHECK(i4.cond == true);
    CHECK(i4.a == 2735444621535);
    CHECK(i4.comp == GT);
    CHECK(i4.b == 1360464549829);
}

TEST_CASE("TEST EVAL"){
    Instruction i("acc = acc + 48 if acc < 460");
    CHECK(i.eval(2026) == 2026);
}