#include <dirent.h>
#include <limits.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

#define BLUE "\x1b[1;34m"
#define RESET "\x1b[0m"

static void
print_file(const char *name, int is_dir, int indent) {
    printf("%*s", indent * 2, "");
    if (is_dir) {
        printf("%s%s%s\n", BLUE, name, RESET);
    } else {
        printf("%s\n", name);
    }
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

        char sub_path[PATH_MAX];
        snprintf(sub_path, sizeof(sub_path), "%s/%s", path, name);

        struct stat st;
        if (lstat(sub_path, &st) == -1) {
            perror(sub_path);
            ret = 1;
            continue;
        }

        if (S_ISDIR(st.st_mode)) {
            print_file(name, 1, indent);
            if (strcmp(name, ".git") == 0) continue;
            if (walk(sub_path, indent + 1)) ret = 1;
        } else {
            print_file(name, 0, indent);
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

    return walk(path, 0);
}
