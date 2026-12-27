CC ?= cc
CPPFLAGS += $(shell pkg-config --cflags x11 cairo)
CFLAGS ?= -Os
LDLIBS += $(shell pkg-config --libs x11 cairo) -lm
FLAGS = -std=c11 -Wall -Wextra -Wpedantic -DVERSION='"$(shell cat VERSION)"' -I.
COMMON = core.c modules/quiz.c modules/logic.c modules/chemistry.c draw.c
DEPS = $(COMMON) edu.h ui.h modules/molecules.h modules/atlas.h modules/families.h modules/data.inc VERSION Makefile

.PHONY: all clean test
ART = assets/kalzium/school.rgb565
all: ruztpi-education

$(ART): $(ART).gz
	gzip -dc $< > $@.tmp && test "$$(wc -c < $@.tmp)" -eq 2174976 && mv $@.tmp $@

ruztpi-education: main.c $(DEPS) | $(ART)
	$(CC) $(CPPFLAGS) $(FLAGS) $(CFLAGS) main.c $(COMMON) $(LDFLAGS) $(LDLIBS) -o $@

tests/check: tests/check.c $(DEPS) | $(ART)
	$(CC) $(CPPFLAGS) $(FLAGS) $(CFLAGS) -DEDU_TEST tests/check.c $(COMMON) $(LDFLAGS) $(LDLIBS) -o $@

test: ruztpi-education tests/check
	./tests/check
	./ruztpi-education --list
	./ruztpi-education --preview tests/home.png
	@for app in hitung bahasa bumi sains logika; do ./ruztpi-education --preview tests/$$app.png $$app || exit 1; done

clean:
	rm -f ruztpi-education tests/check tests/*.png $(ART) $(ART).tmp
