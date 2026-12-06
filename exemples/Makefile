SOURCES := $(shell find $(SOURCEDIR) -name '*.c' -o -name '*.cpp')
EXCEPT := %access.cpp %alloc1.cpp %alloc2.cpp
TESTS := $(addsuffix .test,$(filter-out $(EXCEPT),$(SOURCES)))
CXXFLAGS := -std=c++23 -Wall -Wno-unused-variable -Wno-unused-but-set-variable
CFLAGS := -Wall -Wno-unused-variable -Wno-unused-but-set-variable

.PHONY: all $(TESTS)

all: $(TESTS)

%.c.exe: %.c
	clang -g $(CFLAGS) -o $@ $<

%.cpp.exe: %.cpp
	clang++ -g $(CXXFLAGS) -o $@ $<

$(TESTS):%.test: %.exe
	@echo "$*"
	@valgrind --quiet --leak-check=full --track-origins=yes ./$<

alloc1.cpp.test: alloc1.cpp.exe
	./$<

alloc2.cpp.test: alloc2.cpp.exe
	./$<

constructor-order.cpp.exe: CXXFLAGS = -Wno-reorder
min.cpp.exe: CXXFLAGS = -Wno-literal-conversion