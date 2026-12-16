CXXFLAGS += -std=c++17 -Wall -Wextra -O2
ifeq ($(shell uname -s),Darwin)
SFML_PREFIX ?= $(shell brew --prefix sfml@2)
CPPFLAGS += -I$(SFML_PREFIX)/include
LDFLAGS += -L$(SFML_PREFIX)/lib -Wl,-rpath,$(SFML_PREFIX)/lib
endif

orbit-breaker: src/main.cpp src/Level.hpp
	$(CXX) $(CPPFLAGS) $(CXXFLAGS) src/main.cpp $(LDFLAGS) -lsfml-graphics -lsfml-window -lsfml-system -o $@

.PHONY: run test clean
run: orbit-breaker
	./orbit-breaker

test: tests/level.cpp src/Level.hpp
	$(CXX) $(CXXFLAGS) -Isrc tests/level.cpp -o level-tests
	./level-tests

clean:
	rm -f orbit-breaker level-tests
