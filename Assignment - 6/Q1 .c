#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int data;
    struct Node *next;
} Node;

typedef struct {
    Node *tail;
} CircularLinkedList;


// Create Node
Node* createNode(int data) {
    Node *newNode = (Node*)malloc(sizeof(Node));
    if (!newNode) {
        perror("Memory allocation failed");
        exit(EXIT_FAILURE);
    }
    newNode->data = data;
    newNode->next = NULL;
    return newNode;
}

int is_cll_empty(CircularLinkedList *list) {
    return list->tail == NULL;
}


// Display List
void display_cll(CircularLinkedList *list) {
    if (is_cll_empty(list)) {
        printf("List is empty.\n");
        return;
    }

    Node *current = list->tail->next;
    printf("Circular Linked List: ");

    do {
        printf("%d -> ", current->data);
        current = current->next;
    } while (current != list->tail->next);

    printf("(Head)\n");
}


// Insert at start
void cll_insert_at_start(CircularLinkedList *list, int data) {
    Node *newNode = createNode(data);

    if (is_cll_empty(list)) {
        list->tail = newNode;
        newNode->next = newNode;
    } else {
        newNode->next = list->tail->next;
        list->tail->next = newNode;
    }

    printf("Inserted %d at the start.\n", data);
}


// Insert at end
void cll_insert_at_end(CircularLinkedList *list, int data) {
    Node *newNode = createNode(data);

    if (is_cll_empty(list)) {
        list->tail = newNode;
        newNode->next = newNode;
    } else {
        newNode->next = list->tail->next;
        list->tail->next = newNode;
        list->tail = newNode;
    }

    printf("Inserted %d at the end.\n", data);
}


// Insert after node
void cll_insert_after_node(CircularLinkedList *list, int target, int data) {
    if (is_cll_empty(list)) {
        printf("Cannot insert: List is empty.\n");
        return;
    }

    Node *current = list->tail->next;
    do {
        if (current->data == target) {
            Node *newNode = createNode(data);
            newNode->next = current->next;
            current->next = newNode;

            if (current == list->tail)
                list->tail = newNode;

            printf("Inserted %d after %d.\n", data, target);
            return;
        }
        current = current->next;
    } while (current != list->tail->next);

    printf("Target node %d not found.\n", target);
}


// Insert before node
void cll_insert_before_node(CircularLinkedList *list, int target, int data) {
    if (is_cll_empty(list)) {
        printf("Cannot insert: List is empty.\n");
        return;
    }

    Node *head = list->tail->next;

    // Before head
    if (head->data == target) {
        cll_insert_at_start(list, data);
        return;
    }

    Node *prev = list->tail;
    Node *current = head;

    do {
        if (current->data == target) {
            Node *newNode = createNode(data);
            newNode->next = current;
            prev->next = newNode;

            printf("Inserted %d before %d.\n", data, target);
            return;
        }
        prev = current;
        current = current->next;
    } while (current != head);

    printf("Target node %d not found.\n", target);
}


// Delete Node
void cll_delete_node(CircularLinkedList *list, int key) {
    if (is_cll_empty(list)) {
        printf("Cannot delete: List is empty.\n");
        return;
    }

    Node *head = list->tail->next;
    Node *current = head;
    Node *prev = list->tail;

    do {
        if (current->data == key) {

            // Only one node
            if (current == list->tail && current == head) {
                free(current);
                list->tail = NULL;
                printf("Deleted %d. List is now empty.\n", key);
                return;
            }

            // Delete head
            if (current == head) {
                list->tail->next = head->next;
                free(current);
                printf("Deleted %d (Head node).\n", key);
                return;
            }

            // Delete tail
            if (current == list->tail) {
                prev->next = head;
                list->tail = prev;
                free(current);
                printf("Deleted %d (Tail node).\n", key);
                return;
            }

            // Middle node
            prev->next = current->next;
            free(current);
            printf("Deleted %d (Middle node).\n", key);
            return;
        }

        prev = current;
        current = current->next;
    } while (current != head);

    printf("Node %d not found.\n", key);
}


// Search Node
void cll_search_node(CircularLinkedList *list, int key) {
    if (is_cll_empty(list)) {
        printf("Node %d not found.\n", key);
        return;
    }

    Node *current = list->tail->next;
    int pos = 0;

    do {
        if (current->data == key) {
            printf("Node %d found at position %d.\n", key, pos);
            return;
        }
        current = current->next;
        pos++;
    } while (current != list->tail->next);

    printf("Node %d not found.\n", key);
}



int main() {
    CircularLinkedList list;
    list.tail = NULL;

    cll_insert_at_start(&list, 10);
    cll_insert_at_end(&list, 20);
    cll_insert_at_end(&list, 30);
    display_cll(&list);

    cll_insert_before_node(&list, 20, 15);
    display_cll(&list);

    cll_insert_after_node(&list, 20, 25);
    display_cll(&list);

    cll_delete_node(&list, 10);
    display_cll(&list);

    cll_search_node(&list, 25);

    return 0;
}
