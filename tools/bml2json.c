//
// Created by Simon D on 17/12/2025.
//

#include <bml.h>
#include <cjson/cJSON.h>
#include <stdio.h>
#include <string.h>


void display_blob_warning(const bml_t *bml) {
    static int warning = 0;
    if (bml)
        warning++;
    else if (warning)
        fprintf(stderr, "WARNING: Blob are not supported in JSON (%d blobs changed in string)\n", warning);
}

cJSON *bml_tools_from_bml_node(const bml_t *node) {
    // bml_print_node(node, 0);  // DEBUG
    cJSON *root = NULL;
    switch (node->type) {
        case DICT:
            root = cJSON_CreateObject(); break;
        case ARRAY:
            root = cJSON_CreateArray(); break;
        case STRING:
        case COMMENT:
            root = cJSON_CreateString(node->value_string); break;
        case NUMBER:
            root = cJSON_CreateNumber((double)node->value_int); break;
        case FLOAT:
            root = cJSON_CreateNumber(node->value_float); break;
        case BOOLEAN:
            root = cJSON_CreateBool(node->value_bool); break;
        case BLOB:
            display_blob_warning(node);
            root = cJSON_CreateString(node->value_blob); break;
        case NONE:
            root = cJSON_CreateNull(); break;
        default:
            root = NULL;
    }
    if (!root) {
        printf("NODE NULL\n");
        return NULL;
    }
    if (bml_has_child(node)) {
        if (node->type == DICT) {
            for (bml_t *child = node->child; child; child = child->sibling) {
                cJSON_AddItemToObject(
                    root,
                    child->key,
                    bml_tools_from_bml_node(child)
                );
            }
        } else if (node->type == ARRAY) {
            for (bml_t *child = node->child; child; child = child->sibling) {
                cJSON_AddItemToArray(
                    root,
                    bml_tools_from_bml_node(child)
                );
            }
        } else {
            fprintf(stderr, "WARNING: %s type as a parent node is incompatible with JSON (node is ignored and it's children too)\n", bml_type_string[node->type]);
        }
    }
    if (bml_has_siblings(node)) {
        root->next = bml_tools_from_bml_node(node->sibling);
        root->next->prev = root;
    }
    return root;
}

int main(const int argc, char *argv[]) {
    if (argc < 2 || argc > 4) {
        fprintf(stderr, "Usage: %s <bml_file> [<json_file> -r]\n", argv[0]);
        fprintf(stderr, "  -u  makes the returned json unformatted\n");
        return 1;
    }
    int format = 1;
    if (argc > 3) {
        if (!strcmp(argv[3], "-r"))
            format = 0;
        else
            fprintf(stderr, "Unknown flag %s (ignored)\n", argv[3]);
    }

    FILE *f = fopen(argv[1], "r");
    if (!f) {
        fprintf(stderr, "Could not open file %s\n", argv[1]);
        return 1;
    }
    bml_t *bml = bml_read_tree(f);
    if (!bml) {
        fprintf(stderr, "Could not parse bml file %s\n", argv[1]);
        return 1;
    }
    fclose(f);
    cJSON *root = bml_tools_from_bml_node(bml);
    display_blob_warning(NULL);
    if (!root) {
        fprintf(stderr, "Could not parse bml file %s\n", argv[1]);
    }
    if (argc == 2) {
        char *json = cJSON_Print(root);
        printf("%s\n", json);
        free(json);
        goto clean;
    }
    f = fopen(argv[2], "w");
    if (!f) {
        fprintf(stderr, "Could not open file %s\n", argv[2]);
        return 1;
    }
    const char *json = format ? cJSON_Print(root) : cJSON_PrintUnformatted(root);
    fwrite(json, sizeof(char), strlen(json)*sizeof(char), f);
    fclose(f);
clean:
    cJSON_Delete(root);
    bml_free_node_rec(bml);
    return 0;
}