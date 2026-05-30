# GenomeScanner — GPU-Accelerated Pathogen Detection Engine
# Built on Aho-Corasick DFA multi-pattern matching

CC = gcc
CFLAGS = -std=c11 -Iinclude -D_GNU_SOURCE
WARNINGS = -Wall -Wextra -Werror -Wpedantic -Wno-unused-parameter
LDFLAGS = -lpcre2-8 -lpthread
OPT = -O3 -march=native -flto
DEBUG = -g -O0 -DDEBUG

BUILD = build
OBJ = $(BUILD)/obj
BIN = $(BUILD)/bin
LIB = $(BUILD)/lib

SRCS = src/dna.c src/aho_corasick.c src/arena.c src/patterns.c
OBJS = $(patsubst src/%.c,$(OBJ)/%.o,$(SRCS))

.PHONY: all debug test scan clean

# ─── Default: optimized build ─────────────────────────────────
all: CFLAGS += $(OPT) $(WARNINGS)
all: $(LIB)/libgenome.a
	@echo "Built libgenome.a (optimized)"

# ─── Debug build ──────────────────────────────────────────────
debug: CFLAGS += $(DEBUG) $(WARNINGS)
debug: $(LIB)/libgenome.a
	@echo "Built libgenome.a (debug)"

# ─── Static library ──────────────────────────────────────────
$(LIB)/libgenome.a: $(OBJS) | $(LIB)
	ar rcs $@ $^

$(OBJ)/%.o: src/%.c | $(OBJ)
	$(CC) $(CFLAGS) -c $< -o $@

# ─── Tests ────────────────────────────────────────────────────
test: debug $(BIN)/test_dna
	@echo "Running pathogen scanner tests..."
	$(BIN)/test_dna

$(BIN)/test_dna: tests/test_dna.c $(OBJS) | $(BIN)
	$(CC) $(CFLAGS) $(DEBUG) $< $(OBJS) -o $@ $(LDFLAGS)

# ─── Real genome scan ────────────────────────────────────────
scan: debug $(BIN)/scan_real
	@echo "Scanning 59 real NCBI genomes..."
	$(BIN)/scan_real

$(BIN)/scan_real: tests/scan_real.c $(OBJS) | $(BIN)
	$(CC) $(CFLAGS) $(DEBUG) $< $(OBJS) -o $@ $(LDFLAGS)

# ─── Directories ─────────────────────────────────────────────
$(BUILD) $(OBJ) $(BIN) $(LIB):
	mkdir -p $@

# ─── Clean ────────────────────────────────────────────────────
clean:
	rm -rf $(BUILD)
