#define _DEFAULT_SOURCE

#include <dirent.h>
#include <stdio.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <string.h>

#include "graph.h"
#include "resolver.h"
#include "printer.h"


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
    int n = snprintf(full, PATH_MAX, "%s/%s", build_dir, path);
    if (n < 0 || n >= PATH_MAX) { fprintf(stderr, "path too long: %s/%s\n", build_dir, path); return NULL; };
    full[strlen(full)-1] = 'o';
    
    return full;
}

int _resolve_file(Graph* graph, Target* t, char* full) {
    char* c_file = strdup(full);
    char* o_file_out = _c_to_o(t->build, full);
    char* o_file_in = _c_to_o(t->build, full);

    if (!o_file_out || !o_file_in) return -1;

    Target* new = _create_object_target(graph, c_file, o_file_out);
    vecpush(t->inputs, &o_file_in);
    vecpush(t->deps, &new);
    vecpush(graph->nodes, &new);

    return 0;
}

int _resolve_dir(Graph* graph, Target* t, char* dir_path) {
    // open dir
    DIR* dir = opendir(dir_path);
    if (!dir) { perror("opendir"); return -1; }
    // add dir to required dirs
    char* required_dir = strdup(dir_path);
    btreeins(graph->dirs, &required_dir);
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

    if (closedir(dir) != 0) exit(1);
    return 0;
}

int _resolve_target(Graph* graph, Target* t) {
    // sources
    for (size_t i = 0; i < vecsize(t->sources); i++) {
        char* dir_path = *(char**)vecat(t->sources, i);
        if (_resolve_dir(graph, t, dir_path) != 0)
            return -1;
    }
    // deps -> edges
    for (size_t i = 0; i < vecsize(t->deps); i++) {
        Target* dep = *(Target**)vecat(t->deps, i);
        Edge edge = {t->id, dep->id};
        vecpush(graph->edges, &edge);
    }

    // output
    char* out_name = malloc(PATH_MAX+1);
    if (!out_name) exit(1);
    memset(out_name, 0, PATH_MAX+1);

    int n = 0;

    if (t->kind == S_LIB)
        n = snprintf(out_name, PATH_MAX, "%s/%s.a", t->build, t->name);
    else if (t->kind == D_LIB)
        n = snprintf(out_name, PATH_MAX, "%s/%s.so", t->build, t->name);
    else if (t->kind == EXE)
        n = snprintf(out_name, PATH_MAX, "%s/%s", t->build, t->name);

    if (n < 0 || n >= PATH_MAX) { fprintf(stderr, "path too long: %s/%s\n", t->build, t->name); return -1; };

    vecpush(t->outputs, &out_name);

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