#include "SaveCommand.hpp"

#include "../Application/Application.hpp"

#include "../Table/CsvFormat.hpp"



SaveCommand::SaveCommand(Application* application) {
    this->application   =   application ;
    this->path          =   ""          ;
}



void SaveCommand::execut() {
    std::ofstream stream(this->path, std::ios::out);

    if (stream.is_open() == false) {
        throw std::runtime_error("Invalid File Opening: " + this->path + "! Check that the directory exists, that the path is not a directory and that you have permission to write there.");
    }

    CsvFormat::save(stream, this->application->getTable());


    stream.close();

    if (stream.fail()) {
        throw std::runtime_error("Invalid File Writing: " + this->path + "! Check that there is enough free space. The file may be incomplete.");
    }

    std::cout << "Successfully saved the table to " << this->path << "!" << std::endl;
}
