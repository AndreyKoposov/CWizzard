#define _DEFAULT_SOURCE

#include <dirent.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

#include "graph.h"
#include "resolver.h"


int _resolve_dir(Target* t, char* dir_path) {
    DIR* dir = opendir(dir_path);
    if (!dir) { perror("opendir"); return -1; }

    struct dirent* ent;
    while ((ent = readdir(dir)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
            continue;

        char full[PATH_MAX] = {0};
        int n = snprintf(full, sizeof full, "%s/%s", dir_path, ent->d_name);
        if (n < 0 || (size_t)n >= sizeof full) {
            fprintf(stderr, "path too long: %s/%s\n", dir_path, ent->d_name);
            continue;
        }

        struct stat st;
        if (lstat(full, &st) != 0) { perror(full); continue; }

        if (S_ISREG(st.st_mode)) {
            char* copy = strdup(full);
            if (!copy) { 
                closedir(dir); 
                return -1; 
            }
            vecpush(t->inputs, &copy);
        } else if (S_ISDIR(st.st_mode)) {
            if (_resolve_dir(t, full) != 0) { 
                closedir(dir); 
                return -1; 
            }
        }
    }

    if (closedir(dir) != 0) return -1;
    return 0;
}

int _resolve_target(Target* t) {
    for (size_t i = 0; i < vecsize(t->sources); i++) {
        char* dir_path = *(char**)vecat(t->sources, i);
        if (_resolve_dir(t, dir_path) != 0)
            return -1;
    }

    return 0;
}

int resolve(Vector* graph) {
    for (size_t i = 0; i < vecsize(graph); i++) {
        _resolve_target(*(Target**)vecat(graph, i));
    }

    return 0;
}