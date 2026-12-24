target := build/flute

src_files := \
	src/main.c \
	src/wav.c \

headers := \
	src/constants.h \
	src/wav.h \

.DELETE_ON_ERROR:
$(target): Makefile $(src_files) $(headers)
	clang -Wall -Wextra -o $(target) $(src_files)

.PHONY: clean
clean:
	rm -f $(target)

.PHONY: run
run: $(target)
	$(target)
	afplay gimme.wav
