TARGET = stat_app

CXX = g++

CXXFLAGS = -std=c++17 -Wall -Wextra

SRCS = main.cpp Calculation.cpp GnuplotPlotter.cpp

OBJS = $(SRCS:.cpp=.o)

PLOT_DIR = plots
DATA_DIR = data


all: dirs $(TARGET)

dirs:
	@mkdir -p $(PLOT_DIR) $(DATA_DIR)

$(TARGET): $(OBJS)
	$(CXX) $(OBJS) -o $(TARGET)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
	rm -rf $(PLOT_DIR) $(DATA_DIR)