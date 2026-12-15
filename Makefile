all: droga tests

droga: main.o graphio.o graph.o hashmap.o dijkstra.o output.o
	$(CC) $(CFLAGS) -o $@ $^

tests: test1 test2 test3
	@if ./test1 | diff test1.reference -; then \
	    echo "./test1"; \
	    echo "Test passed"; \
	else \
	    echo "./test1"; \
	    echo "Test failed"; \
	    exit 1; \
	fi
	./test2
	./test3

test1: test1.o dijkstra.o graph.o test1.reference
	$(CC) $(CFLAGS) -o $@ $(filter %.o,$^)

test2: test2.o graph.o graphio.o hashmap.o dijkstra.o
	$(CC) $(CFLAGS) -o $@ $^

test3: test3.o graph.o graphio.o hashmap.o dijkstra.o output.o
	$(CC) $(CFLAGS) -o $@ $^

.PHONY: all tests clean

clean:
	-rm  test1 test2 test3 droga *.o

dijkstra.o: dijkstra.c dijkstra.h graph.h
graph.o: graph.c graph.h
hashmap.o: hashmap.c hashmap.h graph.h
graphio.o: graphio.c graphio.h graph.h hashmap.h
test1.o: test1.c dijkstra.h graph.h
test2.o: test2.c dijkstra.h graph.h graphio.h
output.o: output.c output.h graph.h dijkstra.h
main.o: main.c graphio.h graph.h hashmap.h dijkstra.h output.h
