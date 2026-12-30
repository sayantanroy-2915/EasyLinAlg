INCLUDE = incl
SOURCES = src/main.cpp src/matrix.cpp
SOURCES = $(wildcard src/*.cpp) test/test.cpp
TARGET = test/test.exe

$(TARGET) : $(SOURCES)
	g++ -I$(INCLUDE) $(SOURCES) -o $(TARGET)

run: $(TARGET)
	$(TARGET)