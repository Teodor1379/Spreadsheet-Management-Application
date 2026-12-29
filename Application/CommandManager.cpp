#include "CommandManager.hpp"

#include "../Commands/CommandPointer.hpp"
#include "../Commands/SetCommand.hpp"
#include "../Commands/PrintValCommand.hpp"
#include "../Commands/PrintExprCommand.hpp"
#include "../Commands/PrintValAllCommand.hpp"
#include "../Commands/PrintExprAllCommand.hpp"
#include "../Commands/SaveCommand.hpp"
#include "../Commands/LoadCommand.hpp"
#include "../Commands/ExitCommand.hpp"

#include "../Handlers/SetHandler.hpp"
#include "../Handlers/AddressHandler.hpp"
#include "../Handlers/PathHandler.hpp"
#include "../Handlers/NoArgumentsHandler.hpp"



CommandManager::CommandManager(Application* application) {

    this->application   =   application;
    this->chain         =   new SetHandler({ "SET" }, new SetCommand(application));

    this->chain
        ->setNext(new NoArgumentsHandler    ({ "PRINT", "VAL",  "ALL"   },  new PrintValAllCommand  (application)                   ))
        ->setNext(new AddressHandler        ({ "PRINT", "VAL"           },  new PrintValCommand     (application)                   ))
        ->setNext(new NoArgumentsHandler    ({ "PRINT", "EXPR", "ALL"   },  new PrintExprAllCommand (application)                   ))
        ->setNext(new AddressHandler        ({ "PRINT", "EXPR"          },  new PrintExprCommand    (application)                   ))
        ->setNext(new PathHandler           ({ "SAVE"                   },  new SaveCommand         (application)                   ))
        ->setNext(new PathHandler           ({ "LOAD"                   },  new LoadCommand         (application)                   ))
        ->setNext(new NoArgumentsHandler    ({ "EXIT"                   },  new ExitCommand         (application)                   ));
}



CommandManager::~CommandManager() {
    delete this->chain;

    this->chain = nullptr;
}



void CommandManager::executeCommand(const std::string& line) {
    if (line.find_first_not_of(" \t\r\n") == std::string::npos) {
        return;
    }

    CommandPointer command(this->chain->handle(line));

    command();
}

