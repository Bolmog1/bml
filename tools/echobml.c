//
// Created by Simon D on 17/12/2025.
//

#include <bml.h>

int main(const int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "Usage: %s <bml_file> [<bml_file2>...]\n", argv[0]);
        return 1;
    }
    for (int i = 1; i < argc; i++) {
        printf("%s\n", argv[i]);
        FILE *f = fopen(argv[i], "r");
        if (!f) {
            fprintf(stderr, "Could not open file %s\n", argv[i]);
            return 1;
        }
        bml_t *bml = bml_read_tree(f);
        if (!bml) {
            fprintf(stderr, "Error reading bml file %s\n", argv[i]);
            return 1;
        }
        bml_print_node_rec(bml, 0);
        fclose(f);
        bml_free_node_rec(bml);
    }
}
