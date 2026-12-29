#include "PrintExprAllCommand.hpp"

#include "../Application/Application.hpp"



void PrintExprAllCommand::execut() {

    this->application->getTable().printTableExpr(std::cout);
}
