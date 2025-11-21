CXX      = clang++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra `root-config --cflags`
LDFLAGS  = `root-config --libs`

TARGET   = PlotPoints

SRC      = PlotPoints.cpp ../common/Points.cpp
OBJ      = $(SRC:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJ)

.PHONY: all clean
