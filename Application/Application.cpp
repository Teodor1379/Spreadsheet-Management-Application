#include "Application.hpp"
#include "CommandManager.hpp"



Application& Application::getInstance() {
    static Application instance;

    return instance;
}



void Application::run() {
    Application& application = Application::getInstance();

    CommandManager commandManager(&application);

    Application::print();

    while (application.state != State::E) {
        std::string command;

        std::cout << "Enter the command: ";

        if (std::getline(std::cin, command).fail()) {
            std::cout << std::endl;

            break;
        }

        try {
            commandManager.executeCommand(command);
        } catch (std::exception& exception) {
            std::cerr << "Error: " << exception.what() << std::endl;
        }
    }
}



void Application::print() {
    std::cout << "\n\n\n";

    std::cout << "SET <ADDRESS> <EXPR>"           << '\n';
    std::cout << "SET <ADDRESS>"                  << '\n';
    std::cout << "PRINT VAL <ADDRESS>"            << '\n';
    std::cout << "PRINT VAL <ADDRESS>:<ADDRESS>"  << '\n';
    std::cout << "PRINT EXPR <ADDRESS>"           << '\n';
    std::cout << "PRINT EXPR <ADDRESS>:<ADDRESS>" << '\n';
    std::cout << "PRINT VAL ALL"                  << '\n';
    std::cout << "PRINT EXPR ALL"                 << '\n';
    std::cout << "SAVE <FILE_PATH>"               << '\n';
    std::cout << "LOAD <FILE_PATH>"               << '\n';
    std::cout << "EXIT"                           << '\n';

    std::cout << "\n\n\n";
}
