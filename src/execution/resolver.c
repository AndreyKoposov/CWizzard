#define _DEFAULT_SOURCE

#include <dirent.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

#include "graph.h"
#include "resolver.h"


Target* _create_object_target(Graph* graph, char* source, char* target) {
    Target* t = graph_create_target(graph);
    
    t->name = strdup(target);
    t->kind = OBJ;

    vecpush(t->inputs, &source);
    vecpush(t->outputs, &target);

    return t;
}

char* _c_to_o(char* build_dir, char* path) {
    char* full = malloc(PATH_MAX);
    snprintf(full, PATH_MAX, "%s/%s", build_dir, path);
    full[strlen(full)-1] = 'o';
    
    return full;
}

int _resolve_file(Graph* graph, Target* t, char* full) {
    char* c_file = strdup(full);
    char* o_file_out = _c_to_o(t->build, full);
    char* o_file_in = _c_to_o(t->build, full);

    Target* new = _create_object_target(graph, c_file, o_file_out);
    vecpush(t->inputs, &o_file_in);
    vecpush(t->deps, &new);
    vecpush(graph->nodes, &new);
}

int _resolve_dir(Graph* graph, Target* t, char* dir_path) {
    // open dir
    DIR* dir = opendir(dir_path);
    if (!dir) { perror("opendir"); return -1; }
    // iter dir
    struct dirent* ent;
    while ((ent = readdir(dir)) != NULL) {
        if (strcmp(ent->d_name, ".") == 0 || strcmp(ent->d_name, "..") == 0)
            continue;

        // full path concat
        char full[PATH_MAX] = {0};
        int n = snprintf(full, sizeof full, "%s/%s", dir_path, ent->d_name);
        if (n < 0 || (size_t)n >= sizeof full) {
            fprintf(stderr, "path too long: %s/%s\n", dir_path, ent->d_name);
            return -1;        
        }
        // read file info
        struct stat st;
        if (lstat(full, &st) != 0) { perror(full); continue; }
        // file/dor resolving
        if (S_ISREG(st.st_mode)) {
            if (_resolve_file(graph, t, full) != 0) { 
                closedir(dir); 
                return -1; 
            }
        } 
        if (S_ISDIR(st.st_mode)) {
            if (_resolve_dir(graph, t, full) != 0) { 
                closedir(dir); 
                return -1; 
            }
        }
    }

    if (closedir(dir) != 0) return -1;
    return 0;
}

int _resolve_target(Graph* graph, Target* t) {
    // deps
    for (size_t i = 0; i < vecsize(t->sources); i++) {
        char* dir_path = *(char**)vecat(t->sources, i);
        if (_resolve_dir(graph, t, dir_path) != 0)
            return -1;
    }

    // output
    char* bin_name = malloc(PATH_MAX+1);
    if (!bin_name) exit(1);
    memset(bin_name, 0, PATH_MAX+1);

    if (t->kind == EXE)
        snprintf(bin_name, PATH_MAX, "%s/%s", t->build, t->name);
    if (t->kind == S_LIB)
        snprintf(bin_name, PATH_MAX, "%s/%s.a", t->build, t->name);
    if (t->kind == D_LIB)
        snprintf(bin_name, PATH_MAX, "%s/%s.so", t->build, t->name);
    vecpush(t->outputs, &bin_name);

    return 0;
}

int resolve(Graph* graph) {
    for (size_t i = 0; i < vecsize(graph->nodes); i++) {
        int status = _resolve_target(graph, *(Target**)vecat(graph->nodes, i));
        if (status == -1)
            return -1;
    }

    return 0;
}