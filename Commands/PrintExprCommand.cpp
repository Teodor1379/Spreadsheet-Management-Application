#include "PrintExprCommand.hpp"

#include "../Application/Application.hpp"



PrintExprCommand::PrintExprCommand(Application* application) : AddressCommand(application) {
    this->area  =   false                   ;
    this->upper =   std::make_pair(0, 0)    ;
    this->lower =   std::make_pair(0, 0)    ;
}



void PrintExprCommand::validt() {

    const Area area = AddressCommand::parseArea(this->address);

    this->area  =   (this->address.find(':') != std::string::npos)  ;
    this->upper =   area.upper                                      ;
    this->lower =   area.lower                                      ;
}

void PrintExprCommand::execut() {
    if (this->area) {
        this->printAreaExprExecute();
    } else {
        this->printCellExprExecute();
    }
}



void PrintExprCommand::printCellExprExecute() {
    const std::string text = this->application->getTable().getCellExpr(this->upper.first, this->upper.second);

    std::cout << (text.empty() ? "(empty)" : text) << std::endl;
}

void PrintExprCommand::printAreaExprExecute() {
    this->application->getTable().printAreaExpr(std::cout, this->upper, this->lower);
}
