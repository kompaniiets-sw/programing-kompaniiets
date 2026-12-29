CC = clang
LAB_OPTS = -I./src src/lib.c
C_OPTS = $(MAC_OPTS) -std=gnu11 -g -Wall -Wextra -Werror -Wformat-security -Wfloat-equal -Wshadow -Wconversion -Wlogical-not-parentheses -Wnull-dereference -Wno-unused-variable -Wno-implicit-int-float-conversion -Werror=vla $(LAB_OPTS)
CHECK_LIBS = $(shell pkg-config --cflags --libs check)
COV_OPTS = -fprofile-instr-generate -fcoverage-mapping

.PHONY: all clean prep compile run test valgrind coverage check doxygen

all: clean prep compile test check

clean:
	rm -rf dist

prep:
	mkdir -p dist

compile: main.bin test.bin

main.bin: src/main.c src/lib.c src/lib.h
	$(CC) $(C_OPTS) $< -o ./dist/$@

test.bin: test/test.c src/lib.c src/lib.h
	$(CC) $(C_OPTS) $< -o ./dist/$@ $(CHECK_LIBS)

run: clean prep compile
	./dist/main.bin

test: clean prep compile
	./dist/test.bin

valgrind: clean prep compile
	valgrind --leak-check=full --show-leak-kinds=all --error-exitcode=1 ./dist/main.bin

coverage: clean prep
	$(CC) $(C_OPTS) $(COV_OPTS) test/test.c -o ./dist/test_cov.bin $(CHECK_LIBS)
	LLVM_PROFILE_FILE=dist/test.profraw ./dist/test_cov.bin
	llvm-profdata merge -sparse dist/test.profraw -o dist/test.profdata
	llvm-cov report ./dist/test_cov.bin -instr-profile=dist/test.profdata src/lib.c

check:
	clang-format --verbose --dry-run --Werror src/* test/*
	clang-tidy src/*.c test/*.c --checks=-readability-uppercase-literal-suffix,-readability-magic-numbers,-clang-analyzer-deadcode.DeadStores,-clang-analyzer-security.insecureAPI.rand -- -std=gnu11 -I./src
	cppcheck --enable=all --inconclusive --error-exitcode=1 -v \
		--suppress=missingIncludeSystem -I./src src test
	rm -rf src/*.dump test/*.dump

doxygen:
	doxygen Doxyfile


