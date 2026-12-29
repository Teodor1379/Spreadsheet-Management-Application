CXX			=	g++
CXXFLAGS	=	-Wall -Wpedantic -Wextra -Werror -std=c++11 -MMD -MP

BUILD		=	build
TARGET		=	spreadsheet

DIRECTORIES	=	Application Commands Expressions Functions Functions/LogicalFunctions Functions/AggregateFunctions Handlers Library Operations Operations/UnaryOperations Operations/BinaryOperations Relations Table Utilities

SOURCES		=	$(foreach directory, $(DIRECTORIES), $(wildcard $(directory)/*.cpp))
OBJECTS		=	$(patsubst %.cpp, $(BUILD)/%.o, $(SOURCES))



.PHONY: all clean



all: $(TARGET)



$(TARGET): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

$(BUILD)/%.o: %.cpp
	@mkdir -p $(dir $@)
	$(CXX) $(CXXFLAGS) -c $< -o $@



clean:
	rm -rf $(BUILD) $(TARGET)



-include $(OBJECTS:.o=.d)
