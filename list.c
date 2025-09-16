// list.c - Implementation for the linked list interface
// Make sure this matches the function signatures in list.h

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "list.h"

/* Allocate and return a new list */
list_t *list_alloc() {
    list_t *new_list = (list_t*)malloc(sizeof(list_t));
    if (new_list == NULL) {
        return NULL;
    }
    new_list->head = NULL;
    return new_list;
}

/* Free all nodes and the list itself */
void list_free(list_t *l) {
    if (l == NULL) return;
    
    node_t *current = l->head;
    while (current != NULL) {
        node_t *temp = current;
        current = current->next;
        free(temp);
    }
    free(l);
}

/* Returns node from heap */
node_t * getNode(elem value) {
    node_t *new_node = (node_t*)malloc(sizeof(node_t));
    if (new_node == NULL) {
        return NULL;
    }
    new_node->value = value;
    new_node->next = NULL;
    return new_node;
}

/* Returns the length of the list */
int list_length(list_t *l) {
    if (l == NULL || l->head == NULL) return 0;
    
    int count = 0;
    node_t *current = l->head;
    while (current != NULL) {
        count++;
        current = current->next;
    }
    return count;
}

/* Add element to the back of the list */
void list_add_to_back(list_t *l, elem value) {
    if (l == NULL) return;
    
    node_t *new_node = getNode(value);
    if (new_node == NULL) return;
    
    if (l->head == NULL) {
        l->head = new_node;
    } else {
        node_t *current = l->head;
        while (current->next != NULL) {
            current = current->next;
        }
        current->next = new_node;
    }
}

/* Add element to the front of the list */
void list_add_to_front(list_t *l, elem value) {
    if (l == NULL) return;
    
    node_t *new_node = getNode(value);
    if (new_node == NULL) return;
    
    new_node->next = l->head;
    l->head = new_node;
}

/* Add element at specific index (1-based indexing) */
void list_add_at_index(list_t *l, elem value, int index) {
    if (l == NULL || index < 1) return;
    
    if (index == 1) {
        list_add_to_front(l, value);
        return;
    }
    
    node_t *new_node = getNode(value);
    if (new_node == NULL) return;
    
    node_t *current = l->head;
    int i;
    for (i = 1; i < index - 1 && current != NULL; i++) {
        current = current->next;
    }
    
    if (current == NULL) {
        free(new_node); // Invalid index, free the allocated node
        return;
    }
    
    new_node->next = current->next;
    current->next = new_node;
}

/* Remove element from the back of the list */
elem list_remove_from_back(list_t *l) {
    if (l == NULL || l->head == NULL) return -1;
    
    if (l->head->next == NULL) {
        // Only one element
        elem value = l->head->value;
        free(l->head);
        l->head = NULL;
        return value;
    }
    
    node_t *current = l->head;
    while (current->next->next != NULL) {
        current = current->next;
    }
    
    elem value = current->next->value;
    free(current->next);
    current->next = NULL;
    return value;
}

/* Remove element from the front of the list */
elem list_remove_from_front(list_t *l) {
    if (l == NULL || l->head == NULL) return -1;
    
    node_t *temp = l->head;
    elem value = temp->value;
    l->head = l->head->next;
    free(temp);
    return value;
}

/* Remove element at specific index (1-based indexing) */
elem list_remove_at_index(list_t *l, int index) {
    if (l == NULL || l->head == NULL || index < 1) return -1;
    
    if (index == 1) {
        return list_remove_from_front(l);
    }
    
    node_t *current = l->head;
    int i;
    for (i = 1; i < index - 1 && current != NULL; i++) {
        current = current->next;
    }
    
    if (current == NULL || current->next == NULL) return -1;
    
    node_t *temp = current->next;
    elem value = temp->value;
    current->next = temp->next;
    free(temp);
    return value;
}

/* Check if the given element exists in the list */
bool list_is_in(list_t *l, elem value) {
    if (l == NULL || l->head == NULL) return false;
    
    node_t *current = l->head;
    while (current != NULL) {
        if (current->value == value) {
            return true;
        }
        current = current->next;
    }
    return false;
}

/* Returns the element at the given index (1-based indexing) */
elem list_get_elem_at(list_t *l, int index) {
    if (l == NULL || l->head == NULL || index < 1) return -1;
    
    node_t *current = l->head;
    int i;
    for (i = 1; i < index && current != NULL; i++) {
        current = current->next;
    }
    
    if (current == NULL) return -1;
    return current->value;
}

/* Returns the index at which the given element appears (1-based indexing) */
int list_get_index_of(list_t *l, elem value) {
    if (l == NULL || l->head == NULL) return -1;
    
    node_t *current = l->head;
    int index = 1;
    
    while (current != NULL) {
        if (current->value == value) {
            return index;
        }
        current = current->next;
        index++;
    }
    
    return -1; // Not found
}

/* Prints the list in some format */
void list_print(list_t *l) {
    if (l == NULL) {
        printf("List is NULL\n");
        return;
    }
    
    printf("List (length %d): ", list_length(l));
    node_t *current = l->head;
    while (current != NULL) {
        printf("%d ", current->value);
        current = current->next;
    }
    printf("\n");
}

/* Returns string representation of list */
char* listToString(list_t *l) {
    if (l == NULL || l->head == NULL) {
        char* empty_str = (char*)malloc(5);
        if (empty_str != NULL) {
            strcpy(empty_str, "NULL");
        }
        return empty_str;
    }
    
    // Calculate size needed for format: "num->num->...->NULL"
    int length = list_length(l);
    char* result = (char*)malloc(length * 15 + 10); // rough estimate
    if (result == NULL) return NULL;
    
    result[0] = '\0'; // Initialize empty string
    node_t *current = l->head;
    
    while (current != NULL) {
        char num_str[12];
        sprintf(num_str, "%d", current->value);
        strcat(result, num_str);
        
        if (current->next != NULL) {
            strcat(result, "->");
        }
        
        current = current->next;
    }
    strcat(result, "->NULL");
    
    return result;
}