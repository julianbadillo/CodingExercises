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
    GHOST,
    AT,
    FROM,
    BETWEEN,
    MOVE,
    EXTR,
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
    std::vector<std::string> reverse_deps;
    Instruction();
    Instruction(std::string exp);

    void parse_exp();
    void eval_exp(const std::map<std::string, Instruction> &all_exps);
    void eval_exp_red(const std::map<std::string, std::vector<Instruction>> &all_exps);
};

/**
 * Edge either o1 -> d
 * Or (o1, o2) -> d
 */
class Edge
{
public:
    std::string o1; // origin
    std::string o2; // origin 2: used on Between operations
    std::string d;  // destination
    Coord move;
    OP op = GHOST;
    std::string toString();
};

/**
 * Variable
 */
class Var
{
public:
    std::string id;
    bool eval = false;
    Coord value;
    std::vector<Edge> edges;
    std::string toString();
};

bool can_eval(const Edge &edge, const std::map<std::string, Var> &all_vars);

Coord eval(const Edge &edge, const std::map<std::string, Var> &all_vars);

std::map<std::string, Instruction> build_instructions(const std::vector<std::string> &lines);

void eval_dfs(std::map<std::string, Instruction> &graph, const std::string &id);

std::map<std::string, Var> build_vars_graph(const std::vector<std::string> &lines);

void eval_all_bfs(std::map<std::string, Var> &all_vars);
