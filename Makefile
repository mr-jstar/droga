all: tests

tests: test1 test2
	./test1 | diff test1.reference -
	./test2

test1: test1.o dijkstra.o graph.o test1.reference
	$(CC) $(CFLAGS) -o $@ $(filter %.o,$^)

test2: test2.o graph.o graphio.o hashmap.o dijkstra.o
	$(CC) $(CFLAGS) -o $@ $^

.PHONY: all tests clean

clean:
	-rm  test1 test2 *.o

dijkstra.o: dijkstra.c dijkstra.h graph.h
graph.o: graph.c graph.h
hashmap.o: hashmap.c hashmap.h graph.h
graphio.o: graphio.c graphio.h graph.h hashmap.h
test1.o: test1.c dijkstra.h graph.h
test2.o: test2.c dijkstra.h graph.h graphio.h
