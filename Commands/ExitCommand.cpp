#include "ExitCommand.hpp"

#include "../Application/Application.hpp"



void ExitCommand::execut() {
    this->application->setState(State::E);

    std::cout << "Successfully exited the program!" << std::endl;
}
