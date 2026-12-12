CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2
SRC = $(wildcard src/*.cpp)
HDR = $(wildcard src/*.h)

forma_normal: $(SRC) $(HDR)
	$(CXX) $(CXXFLAGS) -o $@ $(SRC)

clean:
	rm -f forma_normal
