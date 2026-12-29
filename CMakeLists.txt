cmake_minimum_required(VERSION 3.10)

project(Spreadsheet VERSION 1.0 LANGUAGES CXX)



set(CMAKE_CXX_STANDARD          11  )
set(CMAKE_CXX_STANDARD_REQUIRED ON  )
set(CMAKE_CXX_EXTENSIONS        OFF )

if(NOT CMAKE_BUILD_TYPE AND NOT CMAKE_CONFIGURATION_TYPES)
    set(CMAKE_BUILD_TYPE Release CACHE STRING "Build type" FORCE)
endif()



add_executable(spreadsheet
    Application/Application.cpp
    Application/CommandManager.cpp
    Application/Main.cpp

    Commands/AddressCommand.cpp
    Commands/Command.cpp
    Commands/CommandPointer.cpp
    Commands/ExitCommand.cpp
    Commands/LoadCommand.cpp
    Commands/PrintExprAllCommand.cpp
    Commands/PrintExprCommand.cpp
    Commands/PrintValAllCommand.cpp
    Commands/PrintValCommand.cpp
    Commands/SaveCommand.cpp
    Commands/SetCommand.cpp

    Expressions/Evaluator.cpp
    Expressions/Value.cpp

    Functions/Function.cpp

    Functions/LogicalFunctions/FunctionCj.cpp
    Functions/LogicalFunctions/FunctionDj.cpp
    Functions/LogicalFunctions/FunctionIf.cpp
    Functions/LogicalFunctions/FunctionNg.cpp

    Functions/AggregateFunctions/AggregateFunction.cpp
    Functions/AggregateFunctions/FunctionAvg.cpp
    Functions/AggregateFunctions/FunctionCnt.cpp
    Functions/AggregateFunctions/FunctionMax.cpp
    Functions/AggregateFunctions/FunctionMin.cpp
    Functions/AggregateFunctions/FunctionPrd.cpp
    Functions/AggregateFunctions/FunctionSum.cpp

    Handlers/AddressHandler.cpp
    Handlers/CommandHandler.cpp
    Handlers/NoArgumentsHandler.cpp
    Handlers/PathHandler.cpp
    Handlers/SetHandler.cpp

    Library/Graph.cpp
    Library/SegmentTree.cpp

    Operations/Operation.cpp

    Operations/UnaryOperations/UnaryMinus.cpp
    Operations/UnaryOperations/UnaryOperation.cpp
    Operations/UnaryOperations/UnaryPlus.cpp

    Operations/BinaryOperations/BinaryAdd.cpp
    Operations/BinaryOperations/BinaryDiv.cpp
    Operations/BinaryOperations/BinaryMod.cpp
    Operations/BinaryOperations/BinaryMul.cpp
    Operations/BinaryOperations/BinaryOperation.cpp
    Operations/BinaryOperations/BinarySub.cpp

    Relations/Relation.cpp
    Relations/RelationEq.cpp
    Relations/RelationGe.cpp
    Relations/RelationGt.cpp
    Relations/RelationLe.cpp
    Relations/RelationLt.cpp
    Relations/RelationNe.cpp

    Table/CsvFormat.cpp
    Table/Table.cpp

    Utilities/Text.cpp
)

target_compile_options(spreadsheet PRIVATE -Wall -Wpedantic -Wextra -Werror)
