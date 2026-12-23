#include <string>
#include <iostream>
#include <regex>
#include <queue>
#include <vector>
#include <set>
#include "day11.h"

using namespace std;

regex PLUS_RX(R"(acc = acc \+ (-?\d+)( if acc ([<>]) (-?\d+))?)");
regex MINUS_RX(R"(acc = (-?\d+) - acc( if acc ([<>]) (-?\d+))?)");

Instruction::Instruction(string exp)
{
    this->exp = exp;
    parse_exp();
}

void Instruction::parse_exp()
{
    smatch mat;
    if (regex_search(exp, mat, PLUS_RX))
    {
        // for (auto &m : mat)
        //     cout << "'" << m << "', ";
        // cout << endl;
        a = stol(mat[1]);
        op = PLUS;
        // if clause
        if (mat[2] == "")
            cond = false;
        else
        {
            cond = true;
            if (mat[3] == "<")
                comp = LT;
            else
                comp = GT;
            b = stol(mat[4]);
        }
    }
    else if (regex_search(exp, mat, MINUS_RX))
    {
        // for (auto &m : mat)
        //     cout << "'" << m << "', ";
        // cout << endl;
        a = stol(mat[1]);
        op = MINUS;
        // if clause
        if (mat[2] == "")
            cond = false;
        else
        {
            cond = true;
            if (mat[3] == "<")
                comp = LT;
            else
                comp = GT;
            b = stol(mat[4]);
        }
    }
    else
        cout << "NO MATCH: '" << exp << "'" << endl;
}

long Instruction::eval(long acc)
{
    // if condition
    if (cond)
    {
        // not met
        if (comp == LT && !(acc < b))
            return acc;
        if (comp == GT && !(acc > b))
            return acc;
    }
    if (op == PLUS)
        return acc + a;
    if (op == MINUS)
        return a - acc;
    return -1;
}
