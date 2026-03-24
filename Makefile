CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -g
TARGET   = library_mgmt
SRCDIR   = src

SRCS = $(SRCDIR)/main.cpp \
       $(SRCDIR)/LibraryItem.cpp \
       $(SRCDIR)/Items.cpp \
       $(SRCDIR)/Member.cpp \
       $(SRCDIR)/Library.cpp

OBJS = $(SRCS:.cpp=.o)

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CXX) $(CXXFLAGS) -o $@ $^

%.o: %.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

clean:
	rm -f $(SRCDIR)/*.o $(TARGET) *.dat

.PHONY: all clean
