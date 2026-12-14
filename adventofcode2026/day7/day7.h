#include <string>
class Coord
{
public:
    int x;
    int y;
    Coord();
    Coord(int x, int y);
    std::string toString();
};

enum OP
{
    AT,
    FROM,
    BETWEEN,
};

class Instruction
{
public:
    std::string exp;
    std::string id;
    OP op;
    Coord value;
    Coord move;
    bool eval;
    std::vector<std::string> deps;
    Instruction();
    Instruction(std::string exp);

    void parse_exp();
    void eval_exp(const std::map<std::string, Instruction> &all_exps);
};

std::map<std::string, Instruction> build_instructions(const std::vector<std::string> &lines);

void eval_dfs(std::map<std::string, Instruction> &graph, const std::string &id);
