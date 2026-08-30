GCC = gcc
CFLAGS = -Isrc
QWERTSRC = src/qwert.c
QWERTOUTDIR = build/
QWERTBIN = qwert

run:
	mkdir -p $(QWERTOUTDIR)
	$(GCC) $(CFLAGS) $(QWERTSRC) -o $(QWERTOUTDIR)$(QWERTBIN)
	$(QWERTOUTDIR)$(QWERTBIN)

clean:
	rm -rf $(QWERTOUTDIR)