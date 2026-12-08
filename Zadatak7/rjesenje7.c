#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct DirNode {
    char name[100];
    struct DirNode *parent;
    struct DirNode *first_child;
    struct DirNode *next_sibling;
} DirNode;

DirNode *create_dir(char *name, DirNode *parent) {
    DirNode *node = (DirNode *)malloc(sizeof(DirNode));
    strcpy(node->name, name);
    node->parent = parent;
    node->first_child = NULL;
    node->next_sibling = NULL;
    return node;
}

DirNode *find_child(DirNode *current, char *name) {
    DirNode *child = current->first_child;
    while (child != NULL) {
        if (strcmp(child->name, name) == 0) {
            return child;
        }
        child = child->next_sibling;
    }
    return NULL;
}

void cmd_md(DirNode *current, char *name) {
    DirNode *new_dir = create_dir(name, current);
    if (current->first_child == NULL) {
        current->first_child = new_dir;
    } else {
        DirNode *temp = current->first_child;
        while (temp->next_sibling != NULL) {
            temp = temp->next_sibling;
        }
        temp->next_sibling = new_dir;
    }
}

DirNode *cmd_cd(DirNode *current, char *name) {
    if (strcmp(name, "..") == 0) {
        return current->parent;
    }
    return find_child(current, name);
}

DirNode *cmd_cd_up(DirNode *current) {
    return current->parent;
}

void cmd_dir(DirNode *current) {
    printf("\nSadrzaj direktorija [%s]:\n", current->name);
    DirNode *child = current->first_child;
    while (child != NULL) {
        printf("  <DIR>   %s\n", child->name);
        child = child->next_sibling;
    }
}

void free_tree(DirNode *node) {
    if (node == NULL) {
        return;
    }
    free_tree(node->first_child);
    free_tree(node->next_sibling);
    free(node);
}

int main() {
    DirNode *root = create_dir("C:\\", NULL);
    DirNode *current = root;
    int choice;
    char name[100];

    while (1) {
        printf("\nTrenutni direktorij: %s\n", current->name);
        printf("1 - md\n");
        printf("2 - cd dir\n");
        printf("3 - cd..\n");
        printf("4 - dir\n");
        printf("5 - izlaz\n");
        printf("Odabir: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Naziv direktorija: ");
                scanf("%s", name);
                cmd_md(current, name);
                break;
            case 2:
                printf("Naziv direktorija: ");
                scanf("%s", name);
                current = cmd_cd(current, name);
                break;
            case 3:
                current = cmd_cd_up(current);
                break;
            case 4:
                cmd_dir(current);
                break;
            case 5:
                free_tree(root);
                return 0;
        }
    }
}