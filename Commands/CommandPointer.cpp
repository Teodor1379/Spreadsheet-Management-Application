#include "CommandPointer.hpp"



CommandPointer::CommandPointer(CommandPointer&& instance) noexcept {
    this->comm = instance.comm;

    instance.comm = nullptr;
}



CommandPointer::~CommandPointer() {
    delete this->comm;

    this->comm = nullptr;
}



CommandPointer& CommandPointer::operator=(CommandPointer&& instance) noexcept {
    if (this != &instance) {
        delete this->comm;

        this->comm = instance.comm;

        instance.comm = nullptr;
    }

    return *this;
}



void CommandPointer::operator()() {
    if (this->comm == nullptr) {
        throw std::logic_error("Invalid Empty Command Pointer!");
    }

    (*this->comm)();
}
