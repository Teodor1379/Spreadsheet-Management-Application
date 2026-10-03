#ifndef _EVALUATOR_HEADER_INCLUDED_
#define _EVALUATOR_HEADER_INCLUDED_



#include "Value.hpp"


#include "../Operations/Operation.hpp"
#include "../Relations/Relation.hpp"
#include "../Functions/Function.hpp"


#include <cctype>

#include <climits>

#include <cstddef>
#include <cstdlib>


#include <exception>
#include <stdexcept>


#include <algorithm>


#include <utility>


#include <stack>

#include <string>
#include <vector>

#include <unordered_map>



class Table;



enum class TokenType {
    NUMB        = 0,
    ADDR        = 1,
    AREA        = 2,

    OPERATION   = 3,
    RELATIONN   = 4,
    FUNCTIONN   = 5,

    SEPARATOR   = 6,
    PARENTHES   = 7,
    FINALEXPR   = 8,
};



struct Token {
    TokenType                           type;
    std::size_t                         pstn;
    std::string                         text;
    Value                               valu;
    std::pair<std::size_t, std::size_t> addr;
    Area                                area;
    bool                                vald;
};



class Evaluator {
public:
    Evaluator(const std::string&, const Table&, std::size_t, std::size_t);


    Evaluator(const Evaluator&  )   =   delete;
    Evaluator(      Evaluator&& )   =   delete;



public:
    Evaluator& operator=(const  Evaluator&  )   =   delete;
    Evaluator& operator=(       Evaluator&& )   =   delete;



public:
    Value evaluate();



public:
    inline const std::vector<std::pair<std::size_t, std::size_t>>&  getAddrs()  const { return this->addrs; }
    inline const std::vector<Area>&                                 getAreas()  const { return this->areas; }



private:
    struct OperationEntry {
        const Operation*    opert;
        std::size_t         order;
    };

    struct RelationEntry {
        const Relation*     relat;
        std::size_t         order;
    };

    struct FunctionEntry {
        const Function*     funct;
        std::string         names;
        std::size_t         valus;
        std::size_t         oprts;
        std::size_t         relts;
        std::vector<Value>  argts;
        bool                skipd;
        bool                areas;
        bool                valid;
        Area                range;
        std::size_t         order;
    };

    struct BracketEntry {
        std::size_t         valus;
        std::size_t         oprts;
        std::size_t         relts;
        std::size_t         order;
    };



private:
    void processArgmt(const Token&);
    void processAreas(const Token&);
    void processFunct(const Token&);
    void processBegin(const Token&);
    void processOpert(const Token&);
    void processRelat(const Token&);
    void processSeprt(const Token&);
    void processClose(const Token&);
    void processFinal(const Token&);



private:
    void reduceAll(std::size_t, bool);
    void reduceOne(             bool);



private:
    void beginArgument();
    void closeArgument();



private:
    void finishCall(const Token&);



private:
    bool inFunction() const;



private:
    void tokenize();



private:
    std::string pad(std::vector<std::size_t>&) const;



private:
    Token classify(const std::string&, std::size_t) const;



private:
    std::pair<std::size_t, std::size_t> readAddress(const std::string&, std::size_t, bool&) const;



private:
    std::size_t readCoordinate(const std::string&, std::size_t&, std::size_t, std::size_t, bool&) const;



private:
    static bool startsAddress(const std::string&);



private:
    Value lookup(const std::pair<std::size_t, std::size_t>&) const;



private:
    void fail(std::size_t, const std::string&) const;



private:
    static const std::unordered_map<std::string, const Operation*>&   getU();
    static const std::unordered_map<std::string, const Operation*>&   getB();
    static const std::unordered_map<std::string, const Relation*>&    getR();
    static const std::unordered_map<std::string, const Function*>&    getF();



private:
    static Value dummy() { return Value::buildNumbr(0); }



private:
    std::string     exprs;
    const Table*    table;

    std::size_t     row;
    std::size_t     col;

    std::vector<Token>  tokens;
    std::size_t         currnt;

    std::size_t     order;
    std::size_t     skipp;

    bool            opernd;
    bool            closed;

    std::stack<Value>           values;
    std::stack<OperationEntry>  operts;
    std::stack<RelationEntry>   reltns;
    std::stack<FunctionEntry>   fnctns;
    std::stack<BracketEntry>    brckts;

    std::vector<std::pair<std::size_t, std::size_t>>    addrs;
    std::vector<Area>                                   areas;
};



#endif
