#include <dirent.h>
#include <limits.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/stat.h>

#define BLUE "\x1b[1;34m"
#define RESET "\x1b[0m"
#define LEN(a) (sizeof(a) / sizeof((a)[0]))

static int colour;
static const char *skipdescend[] = { ".git", "node_modules", "vendor" };

static void
printfile(const char *name, int is_dir, int indent) {
    printf("%*s", indent * 2, "");
    if (is_dir && colour) {
        printf("%s%s%s\n", BLUE, name, RESET);
    } else {
        printf("%s\n", name);
    }
}

static int
skip(const char *name) {
    for (size_t i = 0; i < LEN(skipdescend); i++) {
        if (strcmp(name, skipdescend[i]) == 0) {
            return 1;
        }
    }

    return 0;
}

static int
walk(const char *path, int indent) {
    DIR *dir = opendir(path);
    int ret = 0;

    if (!dir) {
        perror(path);
        return 1;
    }

    struct dirent *dp;
    while ((dp = readdir(dir)) != NULL) {
        const char *name = dp->d_name;

        if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0) {
            continue;
        }

        char subpath[PATH_MAX];
        if (snprintf(subpath, sizeof(subpath), "%s/%s", path, name) >= (int)sizeof(subpath)) {
            fprintf(stderr, "%s/%s: path too long\n", path, name);
            ret = 1;
            continue;
        }

        struct stat st;
        if (lstat(subpath, &st) == -1) {
            perror(subpath);
            ret = 1;
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            printfile(name, 1, indent);
            if (skip(name)) continue;
            if (walk(subpath, indent + 1)) ret = 1;
        } else {
            printfile(name, 0, indent);
        }
    }

    closedir(dir);
    return ret;
}

int
main(int argc, char **argv) {
    if (argc > 2) {
        fprintf(stderr, "usage: %s [dir]\n", argv[0]);
        return 1;
    }

    /* default path is current dir */
    const char *path = ".";
    if (argc > 1) {
        path = argv[1];
    }

    colour = isatty(STDOUT_FILENO) && !getenv("NO_COLOR");
    return walk(path, 0);
}
