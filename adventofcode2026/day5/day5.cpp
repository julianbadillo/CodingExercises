#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>
#include <regex>
#include <queue>

using namespace std;

regex APPEND(R"(\[(\d)\])");
regex MULT(R"(\[\*(\d)\])");
regex DIV(R"(\[/(\d)\])");
regex REPL(R"(\[(\d)->(\d)\])");
regex OCT(R"(\[oct\])");
regex BKSP(R"(\[bksp\])");

string dec_to_oct(const string &current)
{
    int n = stoi(current);
    if (n == 0)
        return "0";
    string res;
    while (n > 0)
    {
        int x = n % 8;
        res = to_string(x) + res;
        n = n / 8;
    }
    return res;
}

string apply_operation(const string &current, const string &op)
{
    string res;
    if (regex_match(op, APPEND))
    {
        smatch m;
        regex_search(op, m, APPEND);
        string a = m[1];
        if (current == "0")
            res = "" + a;
        else
            res = current + a;
    }
    else if (regex_match(op, MULT))
    {
        smatch m;
        regex_search(op, m, MULT);
        int a = stoi(m[1]);
        res = to_string(a * stoi(current));
    }
    else if (regex_match(op, DIV))
    {
        smatch m;
        regex_search(op, m, DIV);
        int a = stoi(m[1]);
        res = to_string(stoi(current) / a);
    }
    else if (regex_match(op, REPL))
    {
        smatch m;
        regex_search(op, m, REPL);
        string a = m[1];
        string b = m[2];
        res = string(current);
        replace(res.begin(), res.end(), a[0], b[0]);
    }
    else if (regex_match(op, OCT))
    {
        res = dec_to_oct(current);
    }
    else if (regex_match(op, BKSP))
    {
        if (current.length() == 1)
            res = "0";
        else
            res = string(current.substr(0, current.length() - 1));
    }
    return res;
}

int apply_ops(const vector<string> &ops)
{
    string current = "0";
    for (string op : ops)
        current = apply_operation(current, op);
    return stoi(current);
}

bool next_combination(vector<int> &comb, int n)
{
    for (int i = 0; i < comb.size(); i++)
    {
        comb[i]++;
        if (comb[i] == n)
            comb[i] = 0;
        else
            return true;
    }
    return false;
}

int all_combinations(const string &line)
{
    vector<string> ops;
    stringstream ss(line);
    string word;
    // spliting string
    while (ss >> word)
        ops.push_back(word);

    set<int> numbers;
    for (int n = 1; n <= 3; n++)
    {
        vector<string> ops2(n);
        vector<int> comb(n, 0);
        do
        {
            for (int i = 0; i < n; i++)
                ops2[i] = ops[comb[i]];

            for (auto o : ops2)
                cout << o << " ";

            int x = apply_ops(ops2);
            numbers.insert(x);
            cout << " = " << x << endl;
        } while (next_combination(comb, ops.size()));
    }
    int r = 0;
    for (int n : numbers)
        r += n;
    return r;
}

string apply_operation_round(const string &current, const string &op)
{
    string res = apply_operation(current, op);
    // round
    if (res.length() <= 4)
        return res;
    return current;
}

long bfs_combinations(const string &line)
{
    vector<string> ops;
    stringstream ss(line);
    string word;
    // spliting string
    while (ss >> word)
        ops.push_back(word);

    set<int> numbers;
    queue<int> q;
    q.push(0);
    while (!q.empty())
    {
        int current = q.front();
        q.pop();
        // if already in the set
        if (numbers.find(current) != numbers.end())
            continue;
        numbers.insert(current);
        string current_s = to_string(current);

        // apply all operations to current
        for (auto op : ops)
        {
            string next_s = apply_operation_round(to_string(current), op);
            int next = stoi(next_s);
            // not existing
            if (numbers.find(next) == numbers.end())
                q.push(next);
        }
    }
    cout << "set size = " << numbers.size() << endl;
    long s = 0;
    for (int n : numbers)
        s += n;
    return s;
}