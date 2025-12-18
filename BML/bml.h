//
// Created by Simon D on 06/12/2025.
//

#ifndef MESSAGERIE_BML_H
#define MESSAGERIE_BML_H
#include <stddef.h>
#include <stdlib.h>
#include <stdio.h>

#define BML_ALLOC_CHECK(x) if(!x){printf("Error allocating memory\n");exit(-1);}
#define BML_DEBUG 0

typedef enum {
    DICT = 0,
    ARRAY,
    STRING,
    NUMBER,
    FLOAT,
    BOOLEAN,
    NONE,
    COMMENT,
    BLOB,
} bml_type_e;

extern char *bml_type_string[];

typedef enum {
    FALSE = 0,
    TRUE = 1,
} bml_bool_e;

typedef enum {
    SIBLING = 0,
    CHILD = 1,
    PARENT = 2,
} bml_relation_e;


typedef struct bml_s {
    bml_type_e type;                // The type of the contain value
    uint8_t relation_next;          // The relation with the next node
    bml_bool_e is_key;              // Is there a key to define the value ?
    char *key;                      // The key to define the value (NULL terminated)
    size_t value_size;              // The size of the value (and the offset to the next node)
    struct bml_s *sibling;          // The pointer to the next sibling node
    struct bml_s *child;            // The pointer to the first child node
    struct bml_s *parent;           // The pointer to the parent
    union {                         // The value of the node
        double value_float;
        int64_t value_int;
        bml_bool_e value_bool;
        char *value_string;         // Use for string && comment (NULL terminated)
        void *value_blob;
    };
} bml_t;

typedef struct bml_bin_s {
    uint32_t size;
    uint8_t header;
} bml_bin_t;

bml_t *bml_create();
bml_t *bml_create_with_type(bml_type_e type_e);
size_t bml_value_size(const bml_t *node);
void bml_destroy(bml_t *node);
bml_t *bml_add_child(bml_t *node, bml_t *new);
bml_bool_e bml_has_child(const bml_t *node);
bml_bool_e bml_has_siblings(const bml_t *node);
void bml_print_node(const bml_t *node, int indent);
void bml_print_node_rec(const bml_t *node, int indent);
int bml_set_number(bml_t *node, int64_t number);
int bml_set_float(bml_t *node, double number);
int bml_set_bool(bml_t *node, bml_bool_e boolean);
int64_t bml_get_number(const bml_t *node, int64_t *number);
double bml_get_float(const bml_t *node, double *number);
bml_bool_e bml_get_bool(const bml_t *node, bml_bool_e *boolean);
int bml_write_tree(const bml_t *node, FILE *file);
bml_t *bml_read_tree(FILE *file);
void bml_free_node_rec(bml_t *node);

#endif //MESSAGERIE_BML_H