#include "PrintValAllCommand.hpp"

#include "../Application/Application.hpp"



void PrintValAllCommand::execut() {

    this->application->getTable().printTableVal(std::cout);
}
