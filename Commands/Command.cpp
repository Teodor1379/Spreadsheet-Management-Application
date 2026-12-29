#include "Command.hpp"



void Command::operator()() {
    this->validt();
    this->execut();
}
