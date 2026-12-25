CXXFLAGS=-O3 -march=native -fopenmp -std=c++17
BIN=selftest census twins phantom burial return survey horizon historian legacy confound rock hunt2d specimen2d same legacy_order lifetime density persist
all: $(addprefix bin/,$(BIN))
bin/rock: CXXFLAGS+=-ffast-math -fno-finite-math-only
bin/%: %.cpp laws.hpp
	@mkdir -p bin
	$(CXX) $(CXXFLAGS) $< -o $@
clean:
	rm -rf bin
