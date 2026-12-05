#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "day1.h"

using namespace std;

#ifndef TESTING
int main()
{
    string line;
    string long_line;
    while (getline(cin, line))
        long_line += line;
    // cout << long_line << endl;
    int res = shortest_repeat_seq_question(long_line);
    cout << res << endl;
}
#endif