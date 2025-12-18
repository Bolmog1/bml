//
// Created by Simon D on 07/12/2025.
//

#include "../BML/bml.h"
#include <string.h>
#include <stdio.h>

/*
DICT = 0,
ARRAY,
STRING,
NUMBER,
FLOAT,
BOOLEAN,
NONE,
COMMENT,
BLOB,
*/

void test_nodes() {
    bml_t * node_root = bml_create_with_type(ARRAY);
    BML_ALLOC_CHECK(node_root);

    bml_t * node_DICT = bml_create_with_type(DICT);
    BML_ALLOC_CHECK(node_DICT);
    bml_add_child(node_root, node_DICT);

    // SUB-DICT
    bml_t * node_sub11 = bml_create_with_type(STRING);
    BML_ALLOC_CHECK(node_sub11);
    node_sub11->is_key = TRUE;
    node_sub11->key = "Sub1";
    node_sub11->value_string = "Sub1 values";
    bml_add_child(node_DICT, node_sub11);

    bml_t * node_sub21 = bml_create_with_type(STRING);
    BML_ALLOC_CHECK(node_sub21);
    node_sub21->is_key = TRUE;
    node_sub21->key = "Sub2";
    node_sub21->value_string = "Sub2 values";
    bml_add_child(node_DICT, node_sub21);

    bml_t * node_subdict = bml_create_with_type(DICT);
    BML_ALLOC_CHECK(node_subdict);
    node_subdict->is_key = TRUE;
    node_subdict->key = "Subdict";
    bml_add_child(node_DICT, node_subdict);

    bml_t * node_subsub = bml_create_with_type(STRING);
    BML_ALLOC_CHECK(node_subsub);
    node_subsub->value_string = "sub sub values";
    bml_add_child(node_subdict, node_subsub);

    bml_t * node_ARRAY = bml_create_with_type(ARRAY);
    BML_ALLOC_CHECK(node_ARRAY);
    bml_add_child(node_root, node_ARRAY);

    bml_t * node_STRING = bml_create_with_type(STRING);
    BML_ALLOC_CHECK(node_STRING);
    node_STRING->value_string = "this is string";
    bml_add_child(node_root, node_STRING);

    bml_t * node_NUMBER = bml_create_with_type(NUMBER);
    BML_ALLOC_CHECK(node_NUMBER);
    node_NUMBER->value_int = 69;
    bml_add_child(node_root, node_NUMBER);

    bml_t * node_FLOAT = bml_create_with_type(FLOAT);
    BML_ALLOC_CHECK(node_FLOAT);
    node_FLOAT->value_float = 3.14;
    bml_add_child(node_root, node_FLOAT);

    bml_t * node_BOOLEAN = bml_create_with_type(BOOLEAN);
    BML_ALLOC_CHECK(node_BOOLEAN);
    node_BOOLEAN->value_bool = TRUE;
    bml_add_child(node_root, node_BOOLEAN);

    bml_t * node_NONE = bml_create_with_type(NONE);
    BML_ALLOC_CHECK(node_NONE);
    bml_add_child(node_root, node_NONE);

    bml_t * node_COMMENT = bml_create_with_type(COMMENT);
    BML_ALLOC_CHECK(node_COMMENT);
    node_COMMENT->value_string = "this is comment";
    bml_add_child(node_root, node_COMMENT);

    bml_t * node_BLOB = bml_create_with_type(BLOB);
    BML_ALLOC_CHECK(node_BLOB);
    node_BLOB->value_blob = strdup("this is BLOB");
    node_BLOB->value_size = strlen("this is BLOB");
    bml_add_child(node_root, node_BLOB);

    bml_print_node_rec(node_root, 0);

    FILE *f = fopen("tests.bml", "w");
    bml_write_tree(node_root, f);
    fclose(f);

    f = fopen("tests.bml", "r");
    bml_t *new_root_node = bml_read_tree(f);
    fclose(f);

    if (new_root_node)
        bml_print_node_rec(new_root_node, 0);
}

int main(void) {
    test_nodes();

    return 0;
}