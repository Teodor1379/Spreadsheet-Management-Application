#include "Evaluator.hpp"


#include "../Table/Table.hpp"


#include "../Utilities/Text.hpp"


#include "../Operations/UnaryOperations/UnaryPlus.hpp"
#include "../Operations/UnaryOperations/UnaryMinus.hpp"

#include "../Operations/BinaryOperations/BinaryMul.hpp"
#include "../Operations/BinaryOperations/BinaryDiv.hpp"
#include "../Operations/BinaryOperations/BinaryMod.hpp"
#include "../Operations/BinaryOperations/BinaryAdd.hpp"
#include "../Operations/BinaryOperations/BinarySub.hpp"


#include "../Relations/RelationEq.hpp"
#include "../Relations/RelationNe.hpp"
#include "../Relations/RelationLt.hpp"
#include "../Relations/RelationGt.hpp"
#include "../Relations/RelationLe.hpp"
#include "../Relations/RelationGe.hpp"


#include "../Functions/LogicalFunctions/FunctionIf.hpp"
#include "../Functions/LogicalFunctions/FunctionCj.hpp"
#include "../Functions/LogicalFunctions/FunctionDj.hpp"
#include "../Functions/LogicalFunctions/FunctionNg.hpp"

#include "../Functions/AggregateFunctions/FunctionSum.hpp"
#include "../Functions/AggregateFunctions/FunctionPrd.hpp"
#include "../Functions/AggregateFunctions/FunctionCnt.hpp"
#include "../Functions/AggregateFunctions/FunctionMin.hpp"
#include "../Functions/AggregateFunctions/FunctionMax.hpp"
#include "../Functions/AggregateFunctions/FunctionAvg.hpp"



Evaluator::Evaluator(const std::string& expression, const Table& table, std::size_t row, std::size_t col) {
    this->exprs     =   expression  ;
    this->table     =   &table      ;

    this->row       =   row         ;
    this->col       =   col         ;

    this->currnt    =   0           ;

    this->order     =   0           ;
    this->skipp     =   0           ;

    this->opernd    =   true        ;
    this->closed    =   false       ;
}



Value Evaluator::evaluate() {
    const std::size_t first = this->exprs.find_first_not_of(" \t\n\v\f\r");

    if (first != std::string::npos && this->exprs[first] == '=') {
        this->fail(first, "An expression must not start with '='");
    }

    this->tokenize();

    this->brckts.push(BracketEntry{ 0, 0, 0, this->order++ });

    while (true) {
        const Token& token = this->tokens[this->currnt++];

        if (this->closed && (token.type != TokenType::PARENTHES || token.text != ")")) {
            this->fail(token.pstn, token.type == TokenType::FINALEXPR ? "Missing ')'" : "An area must be the only argument of the function");
        }

        switch (token.type) {
            case TokenType::NUMB      :   this->processArgmt(token);    break;
            case TokenType::ADDR      :   this->processArgmt(token);    break;
            case TokenType::AREA      :   this->processAreas(token);    break;

            case TokenType::FUNCTIONN :   this->processFunct(token);    break;
            case TokenType::OPERATION :   this->processOpert(token);    break;
            case TokenType::RELATIONN :   this->processRelat(token);    break;

            case TokenType::SEPARATOR :   this->processSeprt(token);    break;
            case TokenType::PARENTHES :
                if (token.text == "(") {
                    this->processBegin(token);
                } else {
                    this->processClose(token);
                }

                break;
            case TokenType::FINALEXPR :   this->processFinal(token);    return this->values.top();
        }
    }
}



void Evaluator::processArgmt(const Token& token) {
    if (this->opernd == false) {
        this->fail(token.pstn, "Missing operator before '" + token.text + "'");
    }

    Value value = Evaluator::dummy();

    if (token.type == TokenType::NUMB) {
        if (this->skipp == 0) {
            value = token.valu;
        }
    } else {
        if (token.vald) {
            this->addrs.push_back(token.addr);
        }

        if (this->skipp == 0) {
            value = token.vald ? this->lookup(token.addr) : Value::buildFailr();
        }
    }

    this->values.push(value);

    this->opernd = false;
}

void Evaluator::processAreas(const Token& token) {
    if (this->opernd == false) {
        this->fail(token.pstn, "Missing operator before '" + token.text + "'");
    }

    if (this->inFunction() == false) {
        this->fail(token.pstn, "An area can only be the only argument of SUM, PRD, COUNT, MIN, MAX or AVG");
    }

    FunctionEntry& entry = this->fnctns.top();

    const bool first = entry.argts.empty() && this->values.size() == entry.valus && this->operts.size() == entry.oprts && this->reltns.size() == entry.relts;

    if (entry.funct->areas() == false || first == false) {
        this->fail(token.pstn, "An area can only be the only argument of SUM, PRD, COUNT, MIN, MAX or AVG");
    }

    if (token.vald) {
        this->areas.push_back(token.area);
    }

    entry.areas =   true        ;
    entry.valid =   token.vald  ;
    entry.range =   token.area  ;

    this->opernd    =   false   ;
    this->closed    =   true    ;
}

void Evaluator::processFunct(const Token& token) {
    if (this->opernd == false) {
        this->fail(token.pstn, "Missing operator before '" + token.text + "'");
    }

    const std::unordered_map<std::string, const Function*>::const_iterator iterator = Evaluator::getF().find(Text::toUpper(token.text));

    if (iterator == Evaluator::getF().end()) {
        this->fail(token.pstn, "Unknown function '" + token.text + "'");
    }

    const Token& next = this->tokens[this->currnt++];

    if (next.type != TokenType::PARENTHES || next.text != "(") {
        this->fail(next.pstn, "Expected '(' after the function " + iterator->first);
    }

    this->fnctns.push(FunctionEntry{ iterator->second, iterator->first, this->values.size(), this->operts.size(), this->reltns.size(), std::vector<Value>(), false, false, false, Area(), this->order++ });

    this->beginArgument();

    this->opernd = true;
}

void Evaluator::processBegin(const Token& token) {
    if (this->opernd == false) {
        this->fail(token.pstn, "Missing operator before '('");
    }

    this->brckts.push(BracketEntry{ this->values.size(), this->operts.size(), this->reltns.size(), this->order++ });
}

void Evaluator::processOpert(const Token& token) {
    if (this->opernd) {
        const std::unordered_map<std::string, const Operation*>::const_iterator iterator = Evaluator::getU().find(token.text);

        if (iterator == Evaluator::getU().end()) {
            this->fail(token.pstn, "Missing operand before '" + token.text + "'");
        }

        this->operts.push(OperationEntry{ iterator->second, this->order++ });

        return;
    }

    const std::unordered_map<std::string, const Operation*>::const_iterator operation = Evaluator::getB().find(token.text);

    if (operation == Evaluator::getB().end()) {
        this->fail(token.pstn, "The operator '" + token.text + "' is only unary");
    }

    this->reduceAll(operation->second->prcdn(), operation->second->assoc() == 1);

    this->operts.push(OperationEntry{ operation->second, this->order++ });

    this->opernd = true;
}

void Evaluator::processRelat(const Token& token) {
    if (this->opernd) {
        this->fail(token.pstn, "Missing operand before '" + token.text + "'");
    }

    const Relation* relation = Evaluator::getR().at(token.text);

    this->reduceAll(relation->prcdn(), relation->assoc() == 1);

    this->reltns.push(RelationEntry{ relation, this->order++ });

    this->opernd = true;
}

void Evaluator::processSeprt(const Token& token) {
    if (this->opernd) {
        this->fail(token.pstn, "Missing operand before ','");
    }

    if (this->inFunction() == false) {
        this->fail(token.pstn, "Unexpected ','. Commas separate only function arguments");
    }

    this->reduceAll(0, true);

    this->closeArgument();

    const FunctionEntry& entry = this->fnctns.top();

    if (entry.funct->areas()) {
        this->fail(token.pstn, entry.names + " accepts only an area as its argument, like " + entry.names + "(R1C1:R3C3)");
    }

    if (entry.argts.size() >= entry.funct->maximum()) {
        this->fail(token.pstn, "Too many arguments for " + entry.names + ": expected at most " + std::to_string(entry.funct->maximum()));
    }

    this->beginArgument();

    this->opernd = true;
}

void Evaluator::processClose(const Token& token) {
    if (this->inFunction() == false && this->brckts.size() == 1) {
        this->fail(token.pstn, "Unmatched ')'");
    }

    if (this->opernd) {
        this->fail(token.pstn, "Missing operand before ')'");
    }

    this->reduceAll(0, true);

    if (this->inFunction()) {
        this->finishCall(token);
    } else {
        this->brckts.pop();
    }

    this->opernd    =   false   ;
    this->closed    =   false   ;
}

void Evaluator::processFinal(const Token& token) {
    if (this->opernd) {
        this->fail(token.pstn, "Unexpected end of the expression: missing operand");
    }

    if (this->brckts.size() > 1 || this->fnctns.empty() == false) {
        this->fail(token.pstn, "Missing ')'");
    }

    this->reduceAll(0, true);
}



void Evaluator::reduceAll(std::size_t precedence, bool left) {
    const std::size_t oprts = this->inFunction() ? this->fnctns.top().oprts : this->brckts.top().oprts;
    const std::size_t relts = this->inFunction() ? this->fnctns.top().relts : this->brckts.top().relts;

    while (true) {
        const bool hasOperation =   this->operts.size() > oprts ;
        const bool hasRelation  =   this->reltns.size() > relts ;

        if (hasOperation == false && hasRelation == false) {
            break;
        }

        const bool useOperation = hasOperation && (hasRelation == false || this->operts.top().order > this->reltns.top().order);

        const std::size_t top = useOperation ? this->operts.top().opert->prcdn() : this->reltns.top().relat->prcdn();

        if (top < precedence || (top == precedence && left == false)) {
            break;
        }

        this->reduceOne(useOperation);
    }
}

void Evaluator::reduceOne(bool useOperation) {
    Value result = Evaluator::dummy();

    if (useOperation) {
        const OperationEntry entry = this->operts.top();

        this->operts.pop();

        if (entry.opert->arity() == 1) {
            const Value argument = this->values.top();

            this->values.pop();

            if (this->skipp == 0) {
                result = entry.opert->apply(argument);
            }
        } else {
            const Value right   =   this->values.top(); this->values.pop();
            const Value left    =   this->values.top(); this->values.pop();

            if (this->skipp == 0) {
                result = entry.opert->apply(left, right);
            }
        }
    } else {
        const RelationEntry entry = this->reltns.top();

        this->reltns.pop();

        const Value right   =   this->values.top(); this->values.pop();
        const Value left    =   this->values.top(); this->values.pop();

        if (this->skipp == 0) {
            result = entry.relat->apply(left, right);
        }
    }

    this->values.push(result);
}



void Evaluator::beginArgument() {
    FunctionEntry& entry = this->fnctns.top();

    entry.skipd = (this->skipp == 0 && entry.funct->evaluates(entry.argts, entry.argts.size()) == false);

    if (entry.skipd) {
        ++this->skipp;
    }
}

void Evaluator::closeArgument() {
    FunctionEntry& entry = this->fnctns.top();

    entry.argts.push_back(this->values.top());

    this->values.pop();

    if (entry.skipd) {
        --this->skipp;

        entry.skipd = false;
    }
}



void Evaluator::finishCall(const Token& token) {
    Value result = Evaluator::dummy();

    if (this->fnctns.top().areas) {
        const FunctionEntry& entry = this->fnctns.top();

        if (this->skipp == 0) {
            result = entry.valid ? entry.funct->applyArea(*this->table, entry.range) : Value::buildFailr();
        }
    } else {
        this->closeArgument();

        const FunctionEntry& entry = this->fnctns.top();

        if (entry.funct->areas()) {
            this->fail(token.pstn, entry.names + " accepts only an area as its argument, like " + entry.names + "(R1C1:R3C3)");
        }

        if (entry.argts.size() < entry.funct->minimum()) {
            this->fail(token.pstn, "Too few arguments for " + entry.names + ": expected at least " + std::to_string(entry.funct->minimum()));
        }

        if (this->skipp == 0) {
            result = entry.funct->apply(entry.argts);
        }
    }

    this->fnctns.pop();

    this->values.push(result);
}



bool Evaluator::inFunction() const {
    return this->fnctns.empty() == false && this->fnctns.top().order > this->brckts.top().order;
}



void Evaluator::tokenize() {
    std::vector<std::size_t> origins;

    const std::string padded = this->pad(origins);

    bool colon = false;

    std::size_t index = 0;

    while (true) {
        while (index < padded.size() && std::isspace(static_cast<unsigned char>(padded[index]))) {
            ++index;
        }

        if (index >= padded.size()) {
            break;
        }

        const std::size_t begin = index;

        while (index < padded.size() && std::isspace(static_cast<unsigned char>(padded[index])) == false) {
            ++index;
        }

        const std::string   word        =   padded.substr(begin, index - begin) ;
        const std::size_t   position    =   origins[begin]                      ;

        if (word == ":") {
            if (colon || this->tokens.empty() || this->tokens.back().type != TokenType::ADDR) {
                this->fail(position, "Unexpected ':'. Use ':' only between two addresses, like R1C1:R3C3");
            }

            colon = true;
        } else if (colon) {
            if (Evaluator::startsAddress(word) == false) {
                this->fail(position, "Expected an address after ':'");
            }

            bool valid = false;

            const std::pair<std::size_t, std::size_t> address = this->readAddress(word, position, valid);

            Token& token = this->tokens.back();

            token.type  =   TokenType::AREA                                                     ;
            token.text  =   token.text + ":" + word                                             ;
            token.vald  =   token.vald && valid                                                 ;
            token.area  =   Area{
                std::make_pair(std::min(token.addr.first, address.first), std::min(token.addr.second, address.second)),
                std::make_pair(std::max(token.addr.first, address.first), std::max(token.addr.second, address.second)),
            };

            colon = false;
        } else {
            this->tokens.push_back(this->classify(word, position));
        }
    }

    if (colon) {
        this->fail(this->exprs.size(), "Expected an address after ':'");
    }

    this->tokens.push_back(Token{ TokenType::FINALEXPR, this->exprs.size(), std::string(), Evaluator::dummy(), std::pair<std::size_t, std::size_t>(0, 0), Area(), false });
}



std::string Evaluator::pad(std::vector<std::size_t>& origins) const {
    static const std::string SYMBOLS    =   "()[],:+-*/%<>!="       ;
    static const std::string SEPARATED  =   "(),:+-*/%<>!="         ;

    std::string padded;

    padded  .reserve(3 * this->exprs.size());
    origins .reserve(3 * this->exprs.size());

    bool bracket = false;

    std::size_t index = 0;

    while (index < this->exprs.size()) {
        const char c = this->exprs[index];

        if (std::isalnum(static_cast<unsigned char>(c)) == false && std::isspace(static_cast<unsigned char>(c)) == false && SYMBOLS.find(c) == std::string::npos) {
            this->fail(index, std::string("Unexpected character '") + c + "'");
        }

        std::size_t length = 0;

        if (c == '[' || c == ']') {
            bracket = (c == '[');
        } else if (bracket == false) {
            const std::string pair = this->exprs.substr(index, 2);

            if (pair == "==" || pair == "!=" || pair == "<=" || pair == ">=") {
                length = 2;
            } else if (SEPARATED.find(c) != std::string::npos) {
                length = 1;
            }
        }

        if (length == 0) {
            padded.push_back(c);
            origins.push_back(index);

            ++index;

            continue;
        }

        padded.push_back(' ');
        origins.push_back(index);

        for (std::size_t i = 0; i < length; ++i) {
            padded.push_back(this->exprs[index + i]);
            origins.push_back(index + i);
        }

        padded.push_back(' ');
        origins.push_back(index + length);

        index += length;
    }

    return padded;
}



Token Evaluator::classify(const std::string& word, std::size_t position) const {
    Token token{ TokenType::FINALEXPR, position, word, Evaluator::dummy(), std::pair<std::size_t, std::size_t>(0, 0), Area(), false };

    if (std::all_of(word.begin(), word.end(), [](unsigned char c) { return std::isdigit(c) != 0; })) {
        long long number = 0;

        bool overflow = false;

        for (const char c : word) {
            const long long digit = c - '0';

            if (number > (LLONG_MAX - digit) / 10) {
                overflow = true;
            } else {
                number = number * 10 + digit;
            }
        }

        token.type  =   TokenType::NUMB                                             ;
        token.valu  =   overflow ? Value::buildFailr() : Value::buildNumbr(number)  ;
    } else if (Evaluator::startsAddress(word)) {
        token.type  =   TokenType::ADDR                                 ;
        token.addr  =   this->readAddress(word, position, token.vald)   ;
    } else if (std::all_of(word.begin(), word.end(), [](unsigned char c) { return std::isalpha(c) != 0; })) {
        token.type = TokenType::FUNCTIONN;
    } else if (word == "(" || word == ")") {
        token.type = TokenType::PARENTHES;
    } else if (word == ",") {
        token.type = TokenType::SEPARATOR;
    } else if (Evaluator::getR().count(word)) {
        token.type = TokenType::RELATIONN;
    } else if (Evaluator::getU().count(word) || Evaluator::getB().count(word)) {
        token.type = TokenType::OPERATION;
    } else if (word.size() == 1) {
        this->fail(position, "Unexpected character '" + word + "'");
    } else {
        this->fail(position, "Invalid token '" + word + "'. Separate numbers, addresses and function names with an operator");
    }

    return token;
}



std::pair<std::size_t, std::size_t> Evaluator::readAddress(const std::string& word, std::size_t position, bool& valid) const {
    std::size_t index = 1;

    bool rowValid = false;
    bool colValid = false;

    const std::size_t row = this->readCoordinate(word, index, position, this->row, rowValid);

    if (index >= word.size() || std::toupper(static_cast<unsigned char>(word[index])) != 'C') {
        this->fail(position, "Invalid address: expected C after the row. Use an address like R1C1, R[-1]C[0] or R[-1]C3");
    }

    ++index;

    const std::size_t col = this->readCoordinate(word, index, position, this->col, colValid);

    if (index < word.size()) {
        this->fail(position + index, "Missing operator before '" + word.substr(index) + "'");
    }

    valid = rowValid && colValid;

    return std::make_pair(row, col);
}



std::size_t Evaluator::readCoordinate(const std::string& word, std::size_t& index, std::size_t position, std::size_t current, bool& valid) const {
    const std::size_t begin = index;

    const long long LIMIT = static_cast<long long>(INT_MAX) + 1;

    const bool relative = (index < word.size() && word[index] == '[');

    bool negative = false;

    if (relative) {
        ++index;

        if (index < word.size() && (word[index] == '+' || word[index] == '-')) {
            negative = (word[index] == '-');

            ++index;
        }
    }

    const std::size_t digits = index;

    long long number = 0;

    while (index < word.size() && std::isdigit(static_cast<unsigned char>(word[index]))) {
        number = std::min(number * 10 + (word[index] - '0'), LIMIT);

        ++index;
    }

    if (index == digits) {
        this->fail(position + begin, "Invalid address: expected a number. Use an address like R1C1, R[-1]C[0] or R[-1]C3");
    }

    if (relative) {
        if (index >= word.size() || word[index] != ']') {
            this->fail(position + begin, "Invalid address: expected ']'");
        }

        ++index;

        number = static_cast<long long>(current) + (negative ? -number : number);
    }

    valid = (number >= 1 && number <= INT_MAX);

    return valid ? static_cast<std::size_t>(number) : 0;
}



bool Evaluator::startsAddress(const std::string& word) {
    if (word.size() < 2 || std::toupper(static_cast<unsigned char>(word[0])) != 'R') {
        return false;
    }

    return std::isdigit(static_cast<unsigned char>(word[1])) || word[1] == '[';
}



Value Evaluator::lookup(const std::pair<std::size_t, std::size_t>& address) const {
    const Cell* cell = this->table->getCell(address.first, address.second);

    return cell == nullptr ? Value::buildEmpty() : cell->value;
}



void Evaluator::fail(std::size_t position, const std::string& message) const {
    throw std::invalid_argument("Invalid Expression at Position " + std::to_string(position + 1) + ": " + message + "!");
}



const std::unordered_map<std::string, const Operation*>& Evaluator::getU() {
    static const UnaryPlus  PLUS    = UnaryPlus ();
    static const UnaryMinus MINUS   = UnaryMinus();

    static const std::unordered_map<std::string, const Operation*> OPERATIONS = {
        { "+", &PLUS    },
        { "-", &MINUS   },
    };

    return OPERATIONS;
}

const std::unordered_map<std::string, const Operation*>& Evaluator::getB() {
    static const BinaryMul  MUL     = BinaryMul();
    static const BinaryDiv  DIV     = BinaryDiv();
    static const BinaryMod  MOD     = BinaryMod();
    static const BinaryAdd  ADD     = BinaryAdd();
    static const BinarySub  SUB     = BinarySub();

    static const std::unordered_map<std::string, const Operation*> OPERATIONS = {
        { "*", &MUL     },
        { "/", &DIV     },
        { "%", &MOD     },
        { "+", &ADD     },
        { "-", &SUB     },
    };

    return OPERATIONS;
}

const std::unordered_map<std::string, const Relation*>& Evaluator::getR() {
    static const RelationEq EQ      = RelationEq();
    static const RelationNe NE      = RelationNe();
    static const RelationLt LT      = RelationLt();
    static const RelationGt GT      = RelationGt();
    static const RelationLe LE      = RelationLe();
    static const RelationGe GE      = RelationGe();

    static const std::unordered_map<std::string, const Relation*> RELATIONS = {
        { "==", &EQ     },
        { "!=", &NE     },
        { "<",  &LT     },
        { ">",  &GT     },
        { "<=", &LE     },
        { ">=", &GE     },
    };

    return RELATIONS;
}

const std::unordered_map<std::string, const Function*>& Evaluator::getF() {
    static const FunctionIf     IF      = FunctionIf    ();
    static const FunctionCj     CJ      = FunctionCj    ();
    static const FunctionDj     DJ      = FunctionDj    ();
    static const FunctionNg     NG      = FunctionNg    ();

    static const FunctionSum    SUM     = FunctionSum   ();
    static const FunctionPrd    PRD     = FunctionPrd   ();
    static const FunctionCnt    CNT     = FunctionCnt   ();
    static const FunctionMin    MIN     = FunctionMin   ();
    static const FunctionMax    MAX     = FunctionMax   ();
    static const FunctionAvg    AVG     = FunctionAvg   ();

    static const std::unordered_map<std::string, const Function*> FUNCTIONS = {
        { "IF",     &IF     },
        { "AND",    &CJ     },
        { "OR",     &DJ     },
        { "NOT",    &NG     },

        { "SUM",    &SUM    },
        { "PRD",    &PRD    },
        { "COUNT",  &CNT    },
        { "MIN",    &MIN    },
        { "MAX",    &MAX    },
        { "AVG",    &AVG    },
    };

    return FUNCTIONS;
}
