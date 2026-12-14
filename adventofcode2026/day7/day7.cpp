#include <string>
#include <iostream>
#include <regex>
#include <vector>
#include "day7.h"

using namespace std;

regex AT_RX(R"((\w+) is at (-?\d+),(-?\d+))");
regex FROM_RX(R"((\w+) is \+?(-?\d+),\+?(-?\d+) from (\w+))");
regex BETWEEN_RX(R"((\w+) is between (\w+) and (\w+))");

// CHECK(regex_match("1323445", m));
Coord::Coord()
{
    x = -1;
    y = -1;
}
Coord::Coord(int x, int y)
{
    this->x = x;
    this->y = y;
}

string Coord::toString()
{
    return "[" + to_string(this->x) + "," + to_string(this->y) + "]";
}

Instruction::Instruction() {}

Instruction::Instruction(string exp)
{
    this->exp = exp;
    this->eval = false;
    parse_exp();
}

void Instruction::parse_exp()
{
    smatch mat;
    if (regex_search(exp, mat, AT_RX))
    {
        this->id = mat[1];
        this->op = AT;
        this->value = Coord{stoi(mat[2]), stoi(mat[3])};
        this->eval = true;
    }
    else if (regex_search(exp, mat, FROM_RX))
    {
        this->id = mat[1];
        this->op = FROM;
        this->move = Coord{stoi(mat[2]), stoi(mat[3])};
        this->deps.push_back(mat[4]);
    }
    else if (regex_search(exp, mat, BETWEEN_RX))
    {
        this->id = mat[1];
        this->op = BETWEEN;
        this->deps.push_back(mat[2]);
        this->deps.push_back(mat[3]);
    }
    else
    {
        cout << "NO MATCH: '" << exp << "'" << endl;
    }
}

void Instruction::eval_exp(const std::map<std::string, Instruction> &all_exps)
{
    if (this->op == AT)
    {
        this->eval = true;
    }
    else if (this->op == FROM)
    {
        // unexisting deps
        auto ite = all_exps.find(this->deps[0]);
        if (ite == all_exps.end())
            return;
        Instruction inst = ite->second;
        this->value.x = inst.value.x + this->move.x;
        this->value.y = inst.value.y + this->move.y;
        this->eval = true;
        cout << "FROM " << this->value.toString() << endl;
    }
    else if (this->op == BETWEEN)
    {
        // unexisting deps
        auto ite = all_exps.find(this->deps[0]);
        if (ite == all_exps.end())
            return;
        Instruction inst1 = ite->second;
        ite = all_exps.find(this->deps[1]);
        if (ite == all_exps.end())
            return;
        Instruction inst2 = ite->second;
        this->value.x = (inst1.value.x + inst2.value.x) / 2;
        this->value.y = (inst1.value.y + inst2.value.y) / 2;
        this->eval = true;
    }
}

map<string, Instruction> build_instructions(const vector<string> &lines)
{
    map<string, Instruction> all_inst;
    for (auto &l : lines)
    {
        Instruction i1(l);
        all_inst[i1.id] = i1;
    }
    return all_inst;
}

void eval_dfs(map<string, Instruction> &all_inst, const string &id)
{
    auto ite = all_inst.find(id);
    // not found
    if (ite == all_inst.end())
        return;
    Instruction &node = ite->second;
    // base case
    if (node.eval)
        return;
    // find dependencies -- and evaluate them
    for (string &n2 : node.deps)
        eval_dfs(all_inst, n2);
    // eval the node
    node.eval_exp(all_inst);
}
