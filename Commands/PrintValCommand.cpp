#include "PrintValCommand.hpp"

#include "../Application/Application.hpp"



PrintValCommand::PrintValCommand(Application* application) : AddressCommand(application) {
    this->area  =   false                   ;
    this->upper =   std::make_pair(0, 0)    ;
    this->lower =   std::make_pair(0, 0)    ;
}



void PrintValCommand::validt() {

    const Area area = AddressCommand::parseArea(this->address);

    this->area  =   (this->address.find(':') != std::string::npos)  ;
    this->upper =   area.upper                                      ;
    this->lower =   area.lower                                      ;
}

void PrintValCommand::execut() {
    if (this->area) {
        this->printAreaValExecute();
    } else {
        this->printCellValExecute();
    }
}



void PrintValCommand::printCellValExecute() {
    const std::string text = this->application->getTable().getCellVal(this->upper.first, this->upper.second);

    std::cout << (text.empty() ? "(empty)" : text) << std::endl;
}

void PrintValCommand::printAreaValExecute() {
    this->application->getTable().printAreaVal(std::cout, this->upper, this->lower);
}
