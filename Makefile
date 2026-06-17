CFLAGS=-Wall -g
DEPS=matches.h textrw.h

%.o: %.c $(DEPS)
	cc $(CFLAGS) -c -o $@ $<

demo: demo.o gwrite.o ntops.o matches.o
	cc $(CFLAGS) -o $@ $^
