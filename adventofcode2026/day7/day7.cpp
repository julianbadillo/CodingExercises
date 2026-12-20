#include <string>
#include <iostream>
#include <regex>
#include <queue>
#include <vector>
#include <set>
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

void Instruction::eval_exp_red(const map<string, vector<Instruction>> &all_exps)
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
        // if one of them is evaluated - all of them are
        Instruction inst = ite->second[0];
        if (!inst.eval)
            return;
        this->value.x = inst.value.x + this->move.x;
        this->value.y = inst.value.y + this->move.y;
        this->eval = true;
    }
    else if (this->op == BETWEEN)
    {
        // unexisting deps
        auto ite = all_exps.find(this->deps[0]);
        if (ite == all_exps.end())
            return;
        Instruction inst1 = ite->second[0];
        ite = all_exps.find(this->deps[1]);
        if (ite == all_exps.end())
            return;
        Instruction inst2 = ite->second[0];
        // can't be evaluated
        if (!inst1.eval || !inst2.eval)
            return;
        this->value.x = (inst1.value.x + inst2.value.x) / 2;
        this->value.y = (inst1.value.y + inst2.value.y) / 2;
        this->eval = true;
    }
}

string Var::toString()
{
    return "{" + id + ":" + to_string(eval) + " " + value.toString() + "}";
}

string Edge::toString()
{
    if (op == MOVE)
        return "(" + o1 + " -> " + d + ")";
    if (op == BETWEEN)
        return "(" + o1 + " btw " + o2 + " -> " + d + ")";
    if (op == EXTR)
        return "(" + o1 + " ext " + o2 + " -> " + d + ")";
    return "";
}

bool can_eval(const Edge &e, const map<string, Var> &all_vars)
{
    if (e.op == MOVE) // only one dependency
        return all_vars.at(e.o1).eval;
    else if (e.op == BETWEEN || e.op == EXTR) // two dependencies
        return all_vars.at(e.o1).eval && all_vars.at(e.o2).eval;
    return false;
}

Coord eval(const Edge &e, map<string, Var> &all_vars)
{
    // assume can be evaluated!
    if (e.op == MOVE)
        return Coord{all_vars.at(e.o1).value.x + e.move.x, all_vars.at(e.o1).value.y + e.move.y};
    else if (e.op == BETWEEN)
        return Coord{(all_vars.at(e.o1).value.x + all_vars.at(e.o2).value.x) / 2,
                     (all_vars.at(e.o1).value.y + all_vars.at(e.o2).value.y) / 2};
    else if (e.op == EXTR)
        return Coord{2 * all_vars.at(e.o1).value.x - all_vars.at(e.o2).value.x,
                     2 * all_vars.at(e.o1).value.y - all_vars.at(e.o2).value.y};
    return Coord();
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

map<string, Var> build_vars_graph(const vector<string> &lines)
{
    map<string, Var> all_vars;
    for (auto &l : lines)
    {
        Instruction i1(l);
        // add to the graph (if not existing)
        Var &var = all_vars[i1.id];
        var.id = i1.id;
        // evaluated
        if (i1.op == AT)
        {
            var.eval = true;
            var.value = i1.value;
        }
        else if (i1.op == FROM)
        {
            Var &var2 = all_vars[i1.deps[0]];
            var2.id = i1.deps[0];

            // Edge (var2 + move => var)
            Edge edge1;
            edge1.op = MOVE;
            edge1.o1 = var2.id;
            edge1.d = var.id;
            edge1.move = i1.move;
            var2.edges.push_back(edge1);
            // Reverse Edge (var - move => var2)
            Edge edge2;
            edge2.op = MOVE;
            edge2.o1 = var.id;
            edge2.d = var2.id;
            edge1.move = Coord{-i1.move.x, -i1.move.y};
            var.edges.push_back(edge1);
        }
        else if (i1.op == BETWEEN)
        {
            Var &var2 = all_vars[i1.deps[0]];
            var2.id = i1.deps[0];
            Var &var3 = all_vars[i1.deps[1]];
            var3.id = i1.deps[1];

            // (var2 + var3) / 2 => var
            Edge edge1;
            edge1.op = BETWEEN;
            edge1.o1 = var2.id;
            edge1.o2 = var3.id;
            edge1.d = var.id;
            var2.edges.push_back(edge1);
            var3.edges.push_back(edge1);

            // 2*var - var3 => var2
            Edge edge2;
            edge2.op = EXTR;
            edge2.o1 = var.id;
            edge2.o2 = var3.id;
            edge2.d = var2.id;
            var.edges.push_back(edge2);
            var3.edges.push_back(edge2);

            // 2*var - var2 => var3
            Edge edge3;
            edge3.op = EXTR;
            edge3.o1 = var.id;
            edge3.o2 = var2.id;
            edge3.d = var3.id;
            var.edges.push_back(edge3);
            var2.edges.push_back(edge3);
        }
    }
    return all_vars;
}

void eval_all_bfs(map<string, Var> &all_vars)
{
    queue<Edge> qu;
    for (auto &kv : all_vars)
    {
        // if evaluated -> add edges that can be evaluated
        if (kv.second.eval)
        {
            for (auto &e : kv.second.edges)
            {
                // if not evaluated yet, but can be
                if (!all_vars[e.d].eval && can_eval(e, all_vars))
                    qu.push(e);
            }
        }
    }
    while (!qu.empty())
    {
        Edge &e = qu.front();
        qu.pop();
        cout << "Edge: " << e.toString() << endl;
        // already evaluated
        if (all_vars[e.d].eval)
        {
            auto val = eval(e, all_vars);
            if (all_vars[e.d].value.x != val.x || all_vars[e.d].value.y != val.y)
            {
                cout << "ERROR! " << all_vars[e.d].value.toString() << " vs " << val.toString() << endl;
            }
            continue;
        }
        // evaluate dest - mark as evaluated
        all_vars[e.d].value = eval(e, all_vars);
        all_vars[e.d].eval = true;
        // add edges of the destination
        for (auto &e2 : all_vars[e.d].edges)
        {
            // if not evaluated yet, but can be
            //
            if (!all_vars[e2.d].eval && can_eval(e2, all_vars))
                qu.push(e2);
        }
    }
    // TODO solve equation system?
}