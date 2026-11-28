/* See LICENSE file for copyright and license details. */
/* tree - print a directory hierarchy as an indented list. */

#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#define BLUE "\x1b[1;34m"
#define RESET "\x1b[0m"
#define LEN(a) (sizeof(a) / sizeof((a)[0]))

static int colour;
static const char *skipdescend[] = { ".git", "node_modules", "vendor" };

static void
printfile(const char *name, int is_dir, int indent)
{
	printf("%*s", indent * 2, "");
	if (is_dir && colour)
		printf("%s%s%s\n", BLUE, name, RESET);
	else
		printf("%s\n", name);
}

static int
skip(const char *name)
{
	size_t i;
	for (i = 0; i < LEN(skipdescend); i++)
		if (!strcmp(name, skipdescend[i]))
			return 1;

	return 0;
}

static int
walk(const char *path, int indent)
{
	DIR *dir;
	struct dirent *dp;
	struct stat st;
	char subpath[PATH_MAX];
	const char *name;
	int n, ret = 0;

	if (!(dir = opendir(path))) {
		perror(path);
		return 1;
	}

	while ((dp = readdir(dir))) {
		name = dp->d_name;
		if (!strcmp(name, ".") || !strcmp(name, ".."))
			continue;

		n = snprintf(subpath, sizeof(subpath), "%s/%s", path, name);
		if (n < 0 || (size_t)n >= sizeof(subpath)) {
			fprintf(stderr, "%s: path too long\n", subpath);
			ret = 1;
			continue;
		}
		if (lstat(subpath, &st) < 0) {
			perror(subpath);
			ret = 1;
			continue;
		}

		printfile(name, S_ISDIR(st.st_mode), indent);
		if (S_ISDIR(st.st_mode) && !skip(name) &&
		    walk(subpath, indent + 1))
			ret = 1;
	}

	closedir(dir);
	return ret;
}

int
main(int argc, char **argv)
{
	/* default path is current dir */
	const char *path = ".";

	if (argc > 2) {
		fprintf(stderr, "usage: %s [dir]\n", argv[0]);
		return 1;
	}

	if (argc > 1)
		path = argv[1];

	colour = isatty(STDOUT_FILENO) && !getenv("NO_COLOR");
	return walk(path, 0);
}
