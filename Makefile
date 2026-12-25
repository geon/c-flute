target := build/flute

src_files := \
	src/delay.c \
	src/end-hole.c \
	src/flutes/test.c \
	src/junction.c \
	src/main.c \
	src/opening.c \
	src/tone-hole.c \
	src/tube.c \
	src/wav.c \

headers := \
	src/constants.h \
	src/delay.h \
	src/end-hole.h \
	src/flutes/test.h \
	src/junction.h \
	src/opening.h \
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
