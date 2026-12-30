target := build/flute

src_files := \
	src/delay.c \
	src/end-hole.c \
	src/flutes/recorder.c \
	src/flutes/test.c \
	src/fractional-delay.c \
	src/junction.c \
	src/main.c \
	src/note.c \
	src/opening.c \
	src/recorder-jet.c \
	src/tone-hole.c \
	src/tube.c \
	src/wav.c \

headers := \
	src/constants.h \
	src/delay.h \
	src/end-hole.h \
	src/flutes/recorder.h \
	src/flutes/test.h \
	src/fractional-delay.h \
	src/junction.h \
	src/note.h \
	src/opening.h \
	src/recorder-jet.h \
	src/tone-hole.h \
	src/tube.h \
	src/wav.h \

.DELETE_ON_ERROR:
$(target): Makefile $(src_files) $(headers)
	clang -Wall -Wextra -o $(target) $(src_files) -lm

.PHONY: clean
clean:
	rm -f $(target)

.PHONY: run
run: $(target)
	$(target)
	afplay gimme.wav

.PHONY: test
test:
	make --makefile=test-makefile
