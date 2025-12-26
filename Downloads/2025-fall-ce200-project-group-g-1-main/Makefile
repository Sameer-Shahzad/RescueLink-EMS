CXX = g++
CXXFLAGS = -std=gnu++17 -Wall -I. -Inlohmann -O2

SOURCES = \
	main.cpp \
	HeadOffice/HeadOffice.cpp \
	HeadOffice/SeverityCalculator/SeverityCalculator.cpp \
	Station/Station.cpp \
	Volunteer/Volunteer.cpp \
	Public/Public.cpp \
	Authentication/User.cpp \
	Authentication/Authentication.cpp \
	DataStructures/Graph/Graph.cpp \
	DataStructures/PriorityQueue/PriorityQueue.cpp

OBJECTS = $(SOURCES:.cpp=.o)

all: run
objects: $(OBJECTS)
	@echo "✔ Object files up to date"

%.o: %.cpp
	@echo "Compiling $<"
	$(CXX) $(CXXFLAGS) -c $< -o $@

run:
	@make -j$(shell nproc) objects
	@echo ""
	@$(CXX) $(OBJECTS) -o rescuelink && ./rescuelink
clean:
	@echo "Cleaning build files..."
	rm -f $(OBJECTS) rescuelink

rebuild: clean run

.PHONY: all objects run clean rebuild
