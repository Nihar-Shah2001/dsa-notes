# Compiles every solution in every section folder (all but unfinished/) with the flags CSES uses (g++, C++17, -O2). Needs GCC for <bits/stdc++.h>.
CXX ?= g++
CXXFLAGS ?= -std=c++17 -O2 -Wall

.PHONY: all clean
all:
	@mkdir -p build
	@find . -mindepth 2 -name '*.cpp' -not -path './.*' -not -path './build/*' -not -path './unfinished/*' -print0 | \
	  while IFS= read -r -d '' f; do \
	    $(CXX) $(CXXFLAGS) "$$f" -o "build/$$(basename "$$f" .cpp)" || exit 1; \
	  done
	@echo "built $$(ls build | wc -l | tr -d ' ') solutions into build/"

clean:
	rm -rf build
