CXX = g++
CXXFLAGS = -std=c++20 -Wall

TARGET = UTBank
OBJS = main.o Bank.o

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(OBJS)

main.o: main.cpp Bank.h Constants.h DataClasses.h
	$(CXX) $(CXXFLAGS) -c main.cpp

Bank.o: Bank.cpp Bank.h Constants.h DataClasses.h
	$(CXX) $(CXXFLAGS) -c Bank.cpp

clean:
	rm -f $(TARGET) $(OBJS)
