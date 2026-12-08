CXX ?= g++
CXXFLAGS ?= -std=c++11 -Wall -Wextra -I main

COMMON = main/TextUtils.cpp main/CatalogAVL.cpp main/WatchHistory.cpp \
	main/TopKHeap.cpp main/MergeSort.cpp main/OrderStatAVL.cpp main/NetflixSystem.cpp \
	main/ConsoleUI.cpp

TESTS = test_catalog test_history test_topk_sort test_bonus test_system

all: build/mini_netflix

build:
	mkdir -p build

build/mini_netflix: main/main.cpp $(COMMON) | build
	$(CXX) $(CXXFLAGS) main/main.cpp $(COMMON) -o $@

build/%: tests/%.cpp $(COMMON) | build
	$(CXX) $(CXXFLAGS) $(COMMON) $< -o $@

test: $(addprefix build/,$(TESTS))
	@for test in $(TESTS); do echo "Running $$test"; ./build/$$test || exit 1; done

clean:
	rm -rf build

.PHONY: all test clean
