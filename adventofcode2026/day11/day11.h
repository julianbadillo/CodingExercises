#include <string>

enum OP {
    PLUS, MINUS, LT, GT
};

class Instruction
{
public:
    std::string exp;
    long a;
    long b;
    OP op;
    bool cond;
    OP comp;
    Instruction();
    Instruction(std::string exp);
    void parse_exp();
    long eval(long acc);
};
