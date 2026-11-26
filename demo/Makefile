CC = gcc
CFLAGS ?= -std=c11 -g -O0 -Wall -Wextra -Wformat=2
STRICT = -Werror=format-security
PROGRAMS = 01_basic 02_vulnerable 03_memory_leak 04_memory_write 05_secure
BINARIES = $(addprefix build/,$(PROGRAMS))

.PHONY: all demo-risk demo-fixed demo-record check clean
all: $(BINARIES)

build:
	mkdir -p $@

build/02_vulnerable: 02_vulnerable.c sample.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $< $(LDFLAGS) $(LDLIBS) -o $@

build/%: %.c sample.h | build
	$(CC) $(CPPFLAGS) $(CFLAGS) $(STRICT) $< $(LDFLAGS) $(LDLIBS) -o $@

demo-risk: build/02_vulnerable
	./build/02_vulnerable

demo-fixed: build/05_secure
	./build/05_secure

demo-record: build/02_vulnerable build/05_secure
	@$(CC) $(CPPFLAGS) -dM -E -include sample.h -x c - < /dev/null | sed -n 's/^#define SAMPLE_MESSAGE "\(.*\)"$$/DAU VAO CO DINH              | \1/p'
	@printf '%s' 'TRUOC | printf(message)      | '
	@./build/02_vulnerable
	@printf '%s' 'SAU   | printf("%s", ...)    | '
	@./build/05_secure

check: all
	test "$$(./build/01_basic)" = 'Thong bao: Tien do: 100%% | Diem: 8'
	test "$$(./build/02_vulnerable)" = 'Tien do: 100%'
	./build/03_memory_leak >/dev/null
	test "$$(./build/04_memory_write | tail -n 1)" = 'Sau: 7'
	test "$$(./build/05_secure)" = 'Tien do: 100%%'

clean:
	rm -f $(BINARIES)
