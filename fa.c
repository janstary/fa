#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <stdio.h>
#include <err.h>

#include "fa.h"

int aflag = 0;
int qflag = 0;
int vflag = 0;

void
usage(void)
{
	errx(1, "usage: fa [-aqv] file.fa [input] [output]");
}

struct fa*
init(FILE* file)
{
	ssize_t len;
	size_t size = 0;
	struct fa* fa = NULL;
	char *p = NULL;
	char *line = NULL;
	unsigned char i;
	unsigned char o;
	unsigned char s;
	unsigned char t;
	if ((fa = calloc(1, sizeof(struct fa))) == NULL)
		err(1, NULL);
	while ((len = getline(&line, &size, file)) != -1) {
		if (len <= 1)
			continue;
		if (*line == '#')
			continue;
		line[--len] = '\0';
		s = *line;
		p = line;
		if (fa->s == 0)
			/* initial state */
			fa->s = s;
		fa->f[s][0].o = EXISTS;
		while (*++p) {
			if (*(p+1) == '\0') {
				if (*p == ACCEPT) {
					fa->f[s][0].s = ACCEPT;
				} else {
					warnx("trailing '%c'", *p);
					return NULL;
				}
				break;
			}
			i = *p;
			if (fa->f[s][i].s) {
				warnx("%c%c already given", s, i);
				return NULL;
			}
			if (*++p == ':') {
				/* output byte follows */
				if ((o = *++p) == '\0') {
					warnx("truncated instruction");
					return NULL;
				}
				fa->f[s][i].o = o;
				/* transfer state follows */
				if ((t = *++p) == '\0') {
					warnx("truncated instruction");
					return NULL;
				}
			}
			fa->f[s][i].s = t;
		}
	}
	free(line);
	if (ferror(file))
		err(1, "getline");
	return fa;
}

void
print(struct fa* fa)
{
	unsigned int s;
	unsigned int i;
	if (fa == NULL)
		return;
	for (s = 0; s < 256; s++) {
		if (fa->f[s][0].o) {
			putchar(s);
			for (i = 1; i < 256; i++) {
				if (fa->f[s][i].s) {
					putchar(i);
					if (fa->f[s][i].o)
						printf(":%c", fa->f[s][i].o);
					putchar(fa->f[s][i].s);
				}
			}
			if (fa->f[s][0].s)
				putchar(ACCEPT);
			putchar('\n');
		}
	}
}

int
run(struct fa* fa, int iput, int oput)
{
	int r;
	unsigned char s;
	unsigned char i;
	unsigned char o;
	unsigned char t;
	if (fa == NULL)
		return 1;
	while ((r = read(iput, &i, 1)) == 1) {
		fa->t++;
		s = fa->s;
		if ((t = fa->f[s][i].s)) {
			if (vflag) {
				fprintf(stderr, "%lu %c%c", fa->t, s, i);
				if ((o = fa->f[s][i].o))
					fprintf(stderr, ":%c", o);
				fprintf(stderr, "%c\n", t);
			}
			if (!qflag && (o = fa->f[s][i].o))
				putchar(o);
			fa->s = t;
		}
	}
	if (r == -1)
		err(1, NULL);
	return fa->f[fa->s][0].s ? 0 : 1;
}

int
main(int argc, char** argv)
{
	int c;
	FILE* file = NULL;
	struct fa *fa = NULL;
	int iput = STDIN_FILENO;
	int oput = STDOUT_FILENO;

	while ((c = getopt(argc, argv, "aqv")) != -1) switch (c) {
		case 'a':
			aflag = 1;
			break;
		case 'q':
			qflag = 1;
			vflag = 0;
			break;
		case 'v':
			qflag = 0;
			vflag = 1;
			break;
		default:
			usage();
			break;

	}
	argc -= optind;
	argv += optind;

	if (argc == 0)
		usage();

	if ((file = fopen(*argv, "r")) == NULL)
		err(1, "%s", *argv);

	if ((fa = init(file)) == NULL)
		errx(1, "Cannot parse machine in %s", *argv);

	if (aflag) {
		print(fa);
		return 0;
	}

	if (--argc > 0) {
		if ((iput = open(*++argv, O_RDONLY)) == -1)
			err(1, "%s", *argv);
	}

	if (--argc > 0) {
		if ((oput= open(*++argv, O_WRONLY|O_CREAT|O_TRUNC, 0644)) == -1)
			err(1, "%s", *argv);
	}

	return run(fa, iput, oput);
}
