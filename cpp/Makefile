CPP=clang++ -std=c++17
WARN=-Wall -Wextra

all: test.out

test: test.out
	../test.sh test.out solution.cc

test.out: *.cc *.h
	$(CPP) $(WARN) -O3 -o test.out $$(ls *.cc)

# Same build with AddressSanitizer and UBSan, for finding memory bugs. Its times are slow.
debug: *.cc *.h
	$(CPP) $(WARN) -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer -o test_debug.out $$(ls *.cc)
	../test.sh test_debug.out solution.cc

clean:
	rm -f test.out test_debug.out
	rm -rf *.dSYM

.PHONY: all test debug clean
