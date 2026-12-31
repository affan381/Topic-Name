#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Node {
    char word[50], meaning[100];
    struct Node *left, *right;
};

struct Node* create(char w[], char m[]) {
    struct Node *n = malloc(sizeof(struct Node));

    strcpy(n->word, w);
    strcpy(n->meaning, m);
    n->left = n->right = NULL;

    return n;
}

struct Node* insert(struct Node *root, char w[], char m[]) {
    if (root == NULL)
        return create(w, m);

    int c = strcmp(w, root->word);

    if (c < 0)
        root->left = insert(root->left, w, m);
    else if (c > 0)
        root->right = insert(root->right, w, m);
    else
        strcpy(root->meaning, m);

    return root;
}

void search(struct Node *root, char w[]) {
    if (root == NULL) {
        printf("Word not found!\n");
        return;
    }

    int c = strcmp(w, root->word);

    if (c == 0)
        printf("Meaning: %s\n", root->meaning);
    else if (c < 0)
        search(root->left, w);
    else
        search(root->right, w);
}

struct Node* minNode(struct Node *root) {
    while (root->left != NULL)
        root = root->left;

    return root;
}

struct Node* delete(struct Node *root, char w[]) {
    if (root == NULL)
        return NULL;

    int c = strcmp(w, root->word);

    if (c < 0)
        root->left = delete(root->left, w);
    else if (c > 0)
        root->right = delete(root->right, w);
    else {
        if (root->left == NULL) {
            struct Node *temp = root->right;
            free(root);
            return temp;
        }

        if (root->right == NULL) {
            struct Node *temp = root->left;
            free(root);
            return temp;
        }

        struct Node *temp = minNode(root->right);

        strcpy(root->word, temp->word);
        strcpy(root->meaning, temp->meaning);

        root->right = delete(root->right, temp->word);
    }

    return root;
}

void display(struct Node *root) {
    if (root != NULL) {
        display(root->left);
        printf("%s : %s\n", root->word, root->meaning);
        display(root->right);
    }
}

int main() {
    struct Node *root = NULL;
    int ch;
    char w[50], m[100];

    while (1) {
        printf("\n1.Insert\n2.Search\n3.Delete\n4.Display\n5.Exit\n");
        printf("Enter choice: ");
        scanf("%d", &ch);

        switch (ch) {
        case 1:
            printf("Enter word: ");
            scanf("%49s", w);
            printf("Enter meaning: ");
            scanf(" %99[^\n]", m);
            root = insert(root, w, m);
            break;

        case 2:
            printf("Enter word: ");
            scanf("%49s", w);
            search(root, w);
            break;

        case 3:
            printf("Enter word: ");
            scanf("%49s", w);
            root = delete(root, w);
            printf("Deletion completed.\n");
            break;

        case 4:
            display(root);
            break;

        case 5:
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}