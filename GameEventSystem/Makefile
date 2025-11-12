CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -pthread
TARGET1 = GameServer
TARGET2 = AdvancedExample
SRC1 = examples/GameServer.cpp
SRC2 = examples/AdvancedExample.cpp

all: $(TARGET1) $(TARGET2)

$(TARGET1): $(SRC1)
	$(CXX) $(CXXFLAGS) $(SRC1) -o $(TARGET1)

$(TARGET2): $(SRC2)
	$(CXX) $(CXXFLAGS) $(SRC2) -o $(TARGET2)

run: $(TARGET1)
	./$(TARGET1)

run-advanced: $(TARGET2)
	./$(TARGET2)

clean:
	rm -f $(TARGET1) $(TARGET2)

.PHONY: all run run-advanced clean
