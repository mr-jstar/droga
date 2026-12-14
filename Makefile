all: test1

test1: test1.o dijkstra.o graph.o test1.reference
	$(CC) $(CFLAGS) -o $@ $(filter %.o,$^)
	./$@ | diff test1.reference -

dijkstra.o: dijkstra.c dijkstra.h graph.h
graph.o: graph.c graph.h
test1.o: test1.c dijkstra.h graph.h

.PHONY: all clean

clean:
	rm  test1 *.o
