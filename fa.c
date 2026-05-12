#include <stdlib.h>
#include <unistd.h>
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
mkfa(FILE* file)
{
	ssize_t len;
	size_t size = 0;
	char *line = NULL;
	struct fa* fa = NULL;
	if ((fa = calloc(1, sizeof(struct fa))) == NULL)
		err(1, NULL);
	while ((len = getline(&line, &size, file)) != -1)
		fwrite(line, len, 1, stdout);
	free(line);
	if (ferror(file))
		err(1, "getline");
	return fa;
}

int
main(int argc, char** argv)
{
	int c;
	FILE* file = NULL;
	struct fa *fa = NULL;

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
		err(1, NULL);

	if ((fa = mkfa(file)) == NULL)
		errx(1, "Cannot parse machine in %s", *argv);

	return 0;
}
