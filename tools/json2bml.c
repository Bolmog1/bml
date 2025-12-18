//
// Created by Simon D on 17/12/2025.
//

#include <stdio.h>
#include <cjson/cJSON.h>
#include <bml.h>
#include <limits.h>
#include <string.h>

/*
*bml_t *bml_tools_from_json_node(const cJSON *child) {
bml_t *new_child = NULL;
if (cJSON_IsObject(child)) {
new_child = bml_create_with_type(DICT);
} else if (cJSON_IsArray(child)) {
new_child = bml_create_with_type(ARRAY);
} else if (cJSON_IsString(child)) {
new_child = bml_create_with_type(STRING);
new_child->value_string = strdup(child->valuestring);
} else if (cJSON_IsNumber(child)) {
if (child->valueint == INT_MAX || child->valueint == INT_MIN) {
new_child = bml_create_with_type(FLOAT);
new_child->value_float = child->valuedouble;
} else {
new_child = bml_create_with_type(NUMBER);
new_child->value_int = child->valueint;
}
} else if (cJSON_IsBool(child)) {
new_child = bml_create_with_type(BOOLEAN);
new_child->value_bool = cJSON_IsTrue(child);
} else if (cJSON_IsNull(child)) {
new_child = bml_create_with_type(NONE);
} else {
return NULL;
}

if (child->string) {
new_child->is_key = TRUE;
new_child->key = strdup(child->string);
}

if (child->child) {
bml_t *prev = NULL;
for (const cJSON *c = child->child; c; c = c->next) {
bml_t *bml_c = bml_tools_from_json_node(c);
if (!prev)
bml_add_child(new_child, bml_c);
else
prev->sibling = bml_c;
prev = bml_c;
}
}

return new_child;
}*/

bml_t *bml_tools_from_json_node(const cJSON *child) {
    bml_t *new_child = NULL;
    if (!child)
        return NULL;
    if (cJSON_IsObject(child)) {
        new_child = bml_create_with_type(DICT);
    } else if (cJSON_IsArray(child)) {
        new_child = bml_create_with_type(ARRAY);
    } else if (cJSON_IsString(child)) {
        new_child = bml_create_with_type(STRING);
        new_child->value_string = strdup(child->valuestring);
    } else if (cJSON_IsNumber(child)) {
        if (child->valueint == INT_MAX || child->valueint == INT_MIN) {
            new_child = bml_create_with_type(FLOAT);
            new_child->value_float = child->valuedouble;
        } else {
            new_child = bml_create_with_type(NUMBER);
            new_child->value_int = child->valueint;
        }
    } else if (cJSON_IsBool(child)) {
        new_child = bml_create_with_type(BOOLEAN);
        new_child->value_bool = cJSON_IsTrue(child);
    } else if (cJSON_IsNull(child)) {
        new_child = bml_create_with_type(NONE);
    } else {
        return NULL;
    }

    if (cJSON_IsObject(child) || cJSON_IsArray(child)) {
        cJSON * sub;
        cJSON_ArrayForEach(sub, child) {
            bml_add_child(new_child, bml_tools_from_json_node(sub));
        }
    }

    if (child->string) {
        new_child->is_key = TRUE;
        new_child->key = strdup(child->string);
    }

    return new_child;
}

int main(const int argc, char *argv[]) {
    if (argc > 3 || argc < 2) {
        fprintf(stderr, "Usage: %s <json-file> [<bml-file>]\n", argv[0]);
        return 1;
    }
    FILE *f = fopen(argv[1], "r");

    if (!f) {
        fprintf(stderr, "Could not open file %s\n", argv[1]);
        return 1;
    }

    fseek(f, 0, SEEK_END);
    const long size = ftell(f);
    fseek(f, 0, SEEK_SET);
    char *buffer = malloc(size + 1);
    BML_ALLOC_CHECK(buffer);
    fread(buffer, 1, size, f);
    fclose(f);
    cJSON *json_root = cJSON_Parse(buffer);
    free(buffer);
    if (!json_root) {
        fprintf(stderr, "Could not parse JSON %s\n", argv[1]);
    }
    bml_t *bml_root = bml_tools_from_json_node(json_root);
    cJSON_Delete(json_root);
    if (argc == 2) {
        bml_print_node_rec(bml_root, 0);
        bml_free_node_rec(bml_root);
        return 0;
    }
    f = fopen(argv[2], "w");
    if (!f) {
        fprintf(stderr, "Could not open file %s\n", argv[2]);
    }
    bml_write_tree(bml_root, f);
    fclose(f);
    bml_free_node_rec(bml_root);
    return 0;
}