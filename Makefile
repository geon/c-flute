target := build/flute

src_files := \
	src/main.c \

.DELETE_ON_ERROR:
$(target): Makefile $(src_files)
	clang -Wall -Wextra -o $(target) $(src_files)

.PHONY: clean
clean:
	rm -f $(target)

.PHONY: run
run: $(target)
	$(target)
