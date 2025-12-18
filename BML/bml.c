//
// Created by Simon D on 06/12/2025.
//

#include "bml.h"

#include <stdio.h>
#include <string.h>

char *bml_type_string[] = {
    "DICT",
    "ARRAY",
    "STRING",
    "NUMBER",
    "FLOAT",
    "BOOLEAN",
    "NONE",
    "COMMENT",
    "BLOB",
};

uint8_t bml_get_relation(const bml_t *node);

bml_t *bml_create() {
    bml_t *node = calloc(1, sizeof(bml_t));
    BML_ALLOC_CHECK(node);
    return node;
}

bml_t *bml_create_with_type(const bml_type_e type_e) {
    bml_t *node = calloc(1, sizeof(bml_t));
    BML_ALLOC_CHECK(node);
    node->type = type_e;
    return node;
}

size_t bml_value_size(const bml_t *node) {
    switch (node->type) {
        case FLOAT:
            return sizeof(double);
        case NUMBER:
            return sizeof(int64_t);
        case BOOLEAN:
            return sizeof(bml_bool_e);
        case STRING:
        case COMMENT:
            return (strlen(node->value_string) + 1) * sizeof(char);
        case DICT:
        case ARRAY:
        case NONE:
            return 0;
        case BLOB:
            return node->value_size;
    }
    return 0;
}

void bml_destroy(bml_t *node) {
    if (node)
        free(node);
}

bml_t *bml_add_child(bml_t *node, bml_t *new) {
    if (!node || !new)
        return NULL;
    if (!node->child) {
        node->child = new;
        new->parent = node;
        return new;
    }
    bml_t *child = node->child;
    while (child->sibling)
        child = child->sibling;
    child->sibling = new;
    new->parent = node;
    return new;
}

bml_bool_e bml_has_child(const bml_t *node) {
    return node->child != NULL;
}

bml_bool_e bml_has_siblings(const bml_t *node) {
    return node->sibling != NULL;
}

void bml_print_node(const bml_t *node, const int indent) {
    // Print ident
    for (int i = 0; i < indent; i++)
        printf("\t");
    printf("%s ", node->type == COMMENT ? "#":"-");

    #if BML_DEBUG
    printf("%p; ", node);
    printf("NEXT IS ");
    const uint8_t relation = bml_get_relation(node);
    if (relation < 2) {
        printf("%s; ", relation==SIBLING ? "SIBLING" : "CHILD");
    } else {
        printf("PARENT(%d); ", relation-1);
    }
    printf("AS %s KEY; ", node->key ? "A" : "NO");
    printf("(%zuo) ", bml_value_size(node));
    #endif

    // Print key
    if (node->is_key)
        printf("\"%s\"[%lu] : ", node->key, strlen(node->key));
    // Print value
    switch (node->type) {
        case FLOAT:
            printf("FLOAT\t %f", node->value_float); break;
        case NUMBER:
            printf("NUMBER\t %lld", node->value_int); break;
        case BOOLEAN:
            printf("BOOL\t %s", node->value_bool ? "true" : "false"); break;
        case STRING:
            printf("TEXT\t \"%s\"[%lu]", node->value_string, strlen(node->value_string)); break;
        case COMMENT:
            printf("COMMENT\t "); break;
        case DICT:
            printf("DICT"); break;
        case ARRAY:
            printf("ARRAY"); break;
        case NONE:
            printf("NONE"); break;
        case BLOB:
            printf("BLOB\t %p", node->value_blob); break;
    }
    printf("\n");
}

void bml_print_node_rec(const bml_t *node, const int indent) {
    do {
        bml_print_node(node, indent);
        if (bml_has_child(node))
            bml_print_node_rec(node->child, indent + 1);
    } while ((node = node->sibling));
}

/*
 *  NUMBER, FLOAT, BOOLEAN HANDLERS
 */

int bml_set_number(bml_t *node, const int64_t number) {
    if (node->type != NUMBER)
        return -1;
    node->value_int = number;
    return 0;
}

int bml_set_float(bml_t *node, const double number) {
    if (node->type != FLOAT)
        return -1;
    node->value_float = number;
    return 0;
}

int bml_set_bool(bml_t *node, const bml_bool_e boolean) {
    if (node->type != BOOLEAN)
        return -1;
    node->value_float = boolean;
    return 0;
}

int64_t bml_get_number(const bml_t *node, int64_t *number) {
    if (node->type != NUMBER) {
        if (number)
            *number = 0;
        return 0;
    }
    if (number)
        *number = node->value_int;
    return node->value_int;
}

double bml_get_float(const bml_t *node, double *number) {
    if (node->type != FLOAT) {
        if (number)
            *number = 0;
        return 0;
    }
    if (number)
        *number = node->value_float;
    return node->value_float;
}

bml_bool_e bml_get_bool(const bml_t *node, bml_bool_e *boolean) {
    if (node->type != BOOLEAN) {
        if (boolean)
            *boolean = 0;
        return 0;
    }
    if (boolean)
        *boolean = node->value_bool;
    return node->value_bool;
}

uint8_t bml_get_relation(const bml_t *node) {
    if (!node)
        return 0;

    if (bml_has_child(node))
        return CHILD;

    if (bml_has_siblings(node))
        return SIBLING;

    uint8_t up = 0;
    const bml_t *n = node;

    while (n->parent && !bml_has_siblings(n)) {
        n = n->parent;
        up++;

        if (up >= 7) {
            fprintf(stderr, "bml_get_relation: tree depth too great (max. 6)\n");
            exit(1);
        }
    }

    return (uint8_t)(up + 1);
}

int bml_write_node(const bml_t *node, FILE *file) {

    bml_bin_t bin_node;

    // TTTTRRRK -> X = unuse / T = type of data / R = relation with next node / K = is a key associate?
    bin_node.header = 0;
    bin_node.header |= (node->type & 0b00001111) << 4;
    bin_node.header |= (bml_get_relation(node) & 0b00000111) << 1;
    bin_node.header |=  node->is_key & 0b00000001;

    bin_node.size = bml_value_size(node);
    fwrite(&bin_node.header, sizeof(bin_node.header), 1, file);
    fwrite(&bin_node.size, sizeof(bin_node.size), 1, file);

    if (node->is_key) {
        const size_t len = strlen(node->key) + 1;
        fwrite(node->key, len, 1, file);
    }

    switch (node->type) {
        case FLOAT:
            fwrite(&node->value_float, bin_node.size, 1, file);
            break;
        case NUMBER:
            fwrite(&node->value_int, bin_node.size, 1, file);
            break;
        case BOOLEAN:
            fwrite(&node->value_bool, bin_node.size, 1, file);
            break;
        case STRING:
        case COMMENT:
            fwrite(node->value_string, bin_node.size, 1, file);
            break;
        case DICT:
        case ARRAY:
        case NONE:
            break;
        case BLOB:
            fwrite(node->value_blob, bin_node.size, 1, file);
            break;
    }
    return 0;
}

int bml_write_tree(const bml_t *node, FILE *file) {
    do {
        bml_write_node(node, file);
        if (bml_has_child(node))
            bml_write_tree(node->child, file);
    } while ((node = node->sibling));
    return 0;
}

char *bml_read_string(FILE *file) {
    const long pos = ftell(file);
    int c, inc = 0;
    do {
        c = fgetc(file);
        inc++;
    } while (c != '\0' && c != EOF);
    char *str = malloc(sizeof(char) * (inc + 1));
    BML_ALLOC_CHECK(str);
    fseek(file, pos, SEEK_SET);
    fread(str, sizeof(char), inc, file);
    str[inc] = '\0';
    return str;
}

bml_t *bml_read_node(FILE *file) {
    bml_bin_t bin_node;

    const size_t read_header = fread(&bin_node.header, sizeof(uint8_t), 1, file);
    const size_t read_size = fread(&bin_node.size, sizeof(uint32_t), 1, file);
    if (!read_header || !read_size)
        return NULL;
    bml_t *node = bml_create();

    // TTTTRRRK -> X = unuse / T = type of data / R = relation with next node / K = is a key associate?
    node->is_key = bin_node.header & 0b00000001;
    node->relation_next = (bin_node.header & 0b00001110) >> 1;
    node->type = (bin_node.header & 0b11110000) >> 4;
    node->value_size = bin_node.size;

    if (node->is_key)
        node->key = bml_read_string(file);

    // printf("RELATION: %d; SIZE %lu;\n", node->relation_next, node->value_size);  // DEBUG
    if (node->type == ARRAY || node->type == DICT || node->type == NONE) {
        // bml_print_node(node, 0);  // DEBUG
        return node;
    }

    void *data = malloc(node->value_size);
    BML_ALLOC_CHECK(data);
    fread(data, 1, node->value_size, file);
    switch (node->type) {
        case FLOAT:
            node->value_float = *(double *)data;
            goto clean;
        case NUMBER:
            node->value_int = *(int64_t *)data;
            goto clean;
        case BOOLEAN:
            node->value_bool = *(bml_bool_e *)data;
            goto clean;
        case STRING:
        case COMMENT:
            node->value_string = data;
            break;
        case DICT:
        case ARRAY:
        case NONE:
            break;
        case BLOB:
            node->value_blob = data;
            break;
        clean:
            free(data);
    }
    // bml_print_node(node, 0);  // DEBUG
    return node;
}

bml_t *bml_read_tree(FILE *file) {
    bml_t *root = bml_read_node(file);
    bml_t *last = root;

    if (!root)
        return NULL;

    bml_t *new;
    bml_t *parent = NULL;
    while ((new = bml_read_node(file))) {
        if (last->relation_next == CHILD) {  // The new one is a child
            last->child = new;
            new->parent = last;
            parent = last;
        } else if (last->relation_next == SIBLING) {  // The
            last->sibling = new;
            new->parent = parent;
        } else {  // The new one is a parent
            const int up = last->relation_next - 1;

            for (int i = 0; i < up; i++) {
                if (!last->parent)
                    break;
                last = last->parent;
            }

            new->parent = last->parent;
            last->sibling = new;
        }
        last = new;
    }
    return root;
}

void bml_free_node(bml_t *node) {
    if (node->is_key && node->key) {
        free(node->key);
    }
    if (node->type == STRING && node->value_string) {
        free(node->value_string);
    }
    if (node->type == BLOB && node->value_blob) {
        free(node->value_blob);
    }
    free(node);
}

void bml_free_node_rec(bml_t *node) {
    do {
        if (bml_has_child(node))
            bml_free_node_rec(node->child);
        bml_t *next = node->sibling;
        bml_free_node(node);
        node = next;
    } while (node);
}
