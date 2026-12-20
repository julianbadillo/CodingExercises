#include <string>
#include <iostream>
#include <algorithm>
#include <regex>
#include <queue>
#include <vector>
#include <math.h>
#include <set>
#include "day8.h"

using namespace std;

void parse_input(const vector<string> &lines, string &seed, int &start, int &length)
{
    seed = lines[0].substr(6);
    start = stoi(lines[1].substr(16));
    length = stoi(lines[2].substr(17));
}

string simulate_password(const string &seed, int start, int length)
{

    string s = string(seed);
    int n = 1;
    while (s.size() < start - 1 + length)
    {
        string s2 = s.substr(n - 1, n);
        reverse(s2.begin(), s2.end());
        s += s2;
        n++;
    }
    return s.substr(start - 1, length);
}

/**
 * Reduce an index to a position in the seed
 */
int reduce_pos(int seed_size, long pos)
{
    // take only one number - start
    // find the i, and the n
    long prev = pos;
    while (prev >= seed_size)
    {
        // long n = 1;
        // long s = seed_size;
        // while (s + n <= pos)
        // {
        //     s += n;
        //     n++;
        // }
        // gauss add - quadratic equation
        long n = (sqrt(8 * (pos - seed_size) + 1) + 1) / 2;
        long s = seed_size + n * (n - 1) / 2;

        // cout << " n = " << n << endl;
        // cout << " s = " << s << endl;
        long i = pos - s;
        // cout << " i = " << i << endl;
        prev = 2 * (n - 1) - i;
        // cout << " prev = " << prev << endl;
        if (prev < seed_size)
            return prev;
        pos = prev;
    }
    return prev;
}

string simulate_password_long(const string &seed, long start, int length)
{
    string res;
    // int pos = reduce_pos(seed.size(), start);
    // cout << "reduced pos " << pos << endl;
    for (int i = 0; i < length; i++)
    {
        int pos = reduce_pos(seed.size(), start + i - 1);
        res += seed.at(pos);
    }
    return res;
}
