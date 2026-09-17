CXX      = clang++
CXXFLAGS = -std=c++17 -O2 -Wall -Wextra `root-config --cflags`
LDFLAGS  = `root-config --libs`

TARGET   = PlotPoints

SRC      = PlotPoints.cpp ../common/Points.cpp
OBJ      = $(SRC:.cpp=.o)

BINDIR = $(HOME)/bin

# Default rule: build, then install into BINDIR. "all" is declared .PHONY
# below, so the install step runs on every "make" invocation, even when
# $(TARGET) itself was already up to date. The old binary is removed
# first (rather than overwritten in place) to avoid a macOS quirk where
# overwriting an already-signed executable in place can leave a stale
# code-signature cache behind, causing the fresh build to be killed on
# launch even though the file itself is perfectly valid.
all: $(TARGET)
	@mkdir -p $(BINDIR)
	rm -f $(BINDIR)/$(TARGET)
	cp $(TARGET) $(BINDIR)/$(TARGET)
	@echo "Installed $(TARGET) -> $(BINDIR)/$(TARGET)"

$(TARGET): $(OBJ)
	$(CXX) $(OBJ) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(TARGET) $(OBJ)

.PHONY: all clean
