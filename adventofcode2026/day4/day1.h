#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <set>
#include <algorithm>

int shortest_repeat_seq(const std::vector<char> &seq, int min)
{
    // what's the shortest repeating seq
    for (int i = min; i < seq.size(); i++)
    {
        bool works = true;
        for (int j = min; j < seq.size(); j++)
        {
            if (seq[j] != seq[j % i])
            {
                works = false;
                break;
            }
        }
        if (works)
            return i;
    }
    // worst case
    return seq.size();
}

int shortest_repeat_seq_question(const std::string &seq)
{
    // count different chars than ?
    std::set<char> chars;
    for (char c : seq)
        chars.insert(c);
    // otherwise iterate over all possible sequences that include the chars that aren't '?'
    chars.erase('?');
    // if only one other character than ?
    if (chars.size() <= 1)
        return 1;
    int min = chars.size();
    for (int i = min; i < seq.size(); i++)
    {
        bool works = true;
        // first seq
        std::vector<char> first(i);
        for (int j = 0; j < i; j++)
            first[j] = seq[j];
        // check the rest against first
        for (int j = i; j < seq.size(); j++)
        {
            // wildcard, can be ignored
            if (seq[j] == '?')
                continue;
            // wildcard at the begining, needs to be assigned
            if (first[j % i] == '?')
                first[j % i] = seq[j];
            // fail case
            if (seq[j] != first[j % i])
            {
                works = false;
                break;
            }
        }
        if (works)
            return i;
    }

    return seq.length();
}

bool next_iteration(std::vector<int> &jdx, int n)
{
    for (int i = 0; i < jdx.size(); i++)
    {
        jdx[i]++;
        // last iteration
        if (jdx[i] == n && i == jdx.size() - 1)
            return false;
        else if (jdx[i] == n)
            jdx[i] = 0;
        else
            return true;
    }
    // would be reached on empty array
    return false;
}

int all_sequences(const std::string &line)
{
    // std::cout << "         = " << line << std::endl;
    // all possible sequences
    std::set<char> chars;
    for (char c : line)
        chars.insert(c);
    // otherwise iterate over all possible sequences that include the chars that aren't '?'
    chars.erase('?');
    // if only one other character than ?
    if (chars.size() <= 1)
        return 1;
    std::vector<char> charsv;
    for (char c : chars)
        charsv.push_back(c);

    // get the indexes of the ?
    std::vector<int> idx;
    for (int i = 0; i < line.length(); i++)
    {
        if (line[i] == '?')
            idx.push_back(i);
    }
    // for (auto x: idx) std::cout << x << ",";
    // std::cout << std::endl;
    // positions
    std::vector<int> jdx;
    for (int i = 0; i < idx.size(); i++)
        jdx.push_back(0);
    int shortest = line.size();
    // all combinations
    bool goon = true;
    while (goon)
    {
        // set the combination
        std::vector<char> comb(line.size());
        for (int i = 0; i < line.size(); i++)
            comb[i] = line[i];
        for (int i = 0; i < idx.size(); i++)
            comb[idx[i]] = charsv[jdx[i]];
        int length = shortest_repeat_seq(comb, charsv.size());
        if (length < shortest)
        {
            shortest = length;
            // std::cout << "shortest = " << std::string(comb.begin(), comb.end()) << " |" << length << "|" << std::endl;
        }
        // progress to the next one
        goon = next_iteration(jdx, charsv.size());
    }
    return shortest;
}
