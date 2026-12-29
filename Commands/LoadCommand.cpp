#include "LoadCommand.hpp"

#include "../Application/Application.hpp"

#include "../Table/CsvFormat.hpp"



LoadCommand::LoadCommand(Application* application) {
    this->application   =   application ;
    this->path          =   ""          ;
}



void LoadCommand::execut() {
    std::ifstream stream(this->path, std::ios::in);

    if (stream.is_open() == false) {
        throw std::runtime_error("Invalid File Opening: " + this->path + "! Check that the file exists and that you have permission to read it. The current table is unchanged.");
    }


    Table table;

    try {
        CsvFormat::load(stream, table);
    } catch (std::exception& exception) {
        throw std::runtime_error("Invalid File Content: " + this->path + "! " + exception.what() + " The current table is unchanged.");
    }

    stream.close();

    this->application->setTable(std::move(table));

    std::cout << "Successfully loaded the table from " << this->path << "!" << std::endl;
}
