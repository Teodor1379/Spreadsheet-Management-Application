#include "SetCommand.hpp"

#include "../Application/Application.hpp"



SetCommand::SetCommand(Application* application) : AddressCommand(application) {
    this->expression    =   ""                      ;
    this->coordinates   =   std::make_pair(0, 0)    ;
}



void SetCommand::setArguments(const std::vector<std::string>& arguments) {
    this->address       =   arguments[0];
    this->expression    =   arguments[1];
}



void SetCommand::execut() {

    this->application->getTable().setCell(this->coordinates.first, this->coordinates.second, this->expression);

    if (this->expression.empty()) {
        std::cout << "Successfully cleared the cell "   << Table::formatAddress(this->coordinates) << "!" << std::endl;
    } else {
        std::cout << "Successfully set the cell "       << Table::formatAddress(this->coordinates) << "!" << std::endl;
    }
}
