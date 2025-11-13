#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stddef.h>

typedef struct Node {
    void* data;
    struct Node* next;
} Node;

int count(Node*);
void print(Node*);
void clear(Node**);
void scrub(Node**, void*, size_t);
void add(Node**, void*, size_t);
void insert(Node**, void*, size_t, int);

// count
int count(Node* list) {
    int count = 0;
    while(list != NULL){
        list = list->next;
        count++;
    }
    return count;
}

// add
void add(Node** head, void* data, size_t size) {
    Node* current = *head;
    Node* temp = malloc(sizeof(Node));
    
    temp->data = malloc(size);
    memcpy(temp->data, data, size);
    temp->next = NULL;

    if(current == NULL) { 
        *head = temp;
    } else { 
      while(current->next != NULL) current = current->next;
      current->next = temp;
    }
}

// insert
void insert(Node** head, void* data, size_t size, int pos) {
    Node* current = *head;
    Node* temp = malloc(sizeof(Node));
    temp->data = malloc(size);
    memcpy(temp->data, data, size);
    temp->next = NULL;
    
    if(pos == 0){
        temp->next = current;
        *head = temp;
        return;
    }
    
    while(current->next != NULL && pos-1) {
        current = current->next;
        pos--;
    }
    
    if(pos-1 > 0) {
        free(temp->data);
        free(temp);
        return; //invalid position
    }
    
    if(current->next == NULL) current->next = temp;  
    else {
        temp->next = current->next;
        current->next = temp;
    }
}

// scrub
void scrub(Node** head, void* data, size_t size) {
    Node* current = *head;
    Node* prev = NULL;

    while (current != NULL && memcmp(current->data, data, size) != 0) {
        prev = current;
        current = current->next;
    }

    if (current == NULL) return;
    if (prev == NULL) {
        *head = current->next;
    } else {
        prev->next = current->next;
    }
    
    free(current->data);
    free(current);
}

// clear
void clear(Node** head) {
    Node* prev;
    Node* curr = *head;
    while(curr != NULL) {
        prev = curr;
        curr = curr->next;
        free(prev->data);
        free(prev);
    }
    *head = NULL;
}

// print
// needs some work! try and not use chatgpt and then later check if its safe when you get it to work
void print(Node* list) {
    while(list != NULL){
        printf("[ data: %s ]", list->data);
        if(list->next != NULL) printf(" -> ");
        list = list->next;
    }
    printf("\n");
}
