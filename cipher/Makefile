CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra
LIBS = -lcrypto++

# Основная программа (с использованием фильтров)
TARGET = cipher_program
SOURCES = main.cpp

all: $(TARGET) $(TARGET_ALT)

$(TARGET): $(SOURCES)
	$(CXX) $(CXXFLAGS) -o $(TARGET) $(SOURCES) $(LIBS)

$(TARGET_ALT): $(SOURCES_ALT)
	$(CXX) $(CXXFLAGS) -o $(TARGET_ALT) $(SOURCES_ALT) $(LIBS)

clean:
	rm -f $(TARGET) $(TARGET_ALT) *.o

.PHONY: clean all
