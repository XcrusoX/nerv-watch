CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall -Wextra -Werror

all: nerv-watch

nerv-watch: main.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

test: nerv-watch
	! ./nerv-watch >/dev/null 2>&1

clean:
	rm -f nerv-watch
