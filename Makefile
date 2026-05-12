BINS	= fa
MANS	= fa.1

CFLAGS	= -Wall -pedantic

PREFIX	= ${HOME}
BINDIR	= ${PREFIX}/bin
MANDIR	= ${PREFIX}/man/man1

all: ${BINS}

fa: fa.c fa.h
	${CC} ${CFLAGS} -o fa fa.c

lint: ${MANS}
	mandoc -Tlint -Wstyle ${MANS}

readme: ${MANS} lint
	mandoc -Tmarkdown fa.1 > README.md

test: ${BINS}
	./fa -a tolower.fa              | diff -w - tolower.fa
	./fa -a toupper.fa              | diff -w - toupper.fa
	./fa tolower.fa < tolower.in    | diff -w - tolower.out
	./fa toupper.fa < toupper.in    | diff -w - toupper.out
	./fa -q tolower.fa < tolower.in | diff -w - /dev/null
	./fa -q toupper.fa < toupper.in | diff -w - /dev/null

	if ! ./fa false.fa < /dev/null ; then true ; else false ; fi
	./fa true.fa < /dev/null

install: ${BINS} ${MANS}
	install -d -m 0755 ${BINDIR} && install -m 0755 ${BINS} ${BINDIR}
	install -d -m 0755 ${MANDIR} && install -m 0644 ${MANS} ${MANDIR}
	
clean:
	rm -f ${BINS} ${OBJS} *.core *~
