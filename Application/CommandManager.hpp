#ifndef _COMMAND_MANAGER_HEADER_INCLUDED_
#define _COMMAND_MANAGER_HEADER_INCLUDED_



#include <string>



class Application;
class CommandHandler;



class CommandManager {
public:
    explicit CommandManager(Application*);

    CommandManager(const CommandManager&) = delete;



public:
    ~CommandManager();



public:
    CommandManager& operator=(const CommandManager&) = delete;



public:
    void executeCommand(const std::string&);



private:
    Application*    application;
    CommandHandler* chain;
};



#endif
