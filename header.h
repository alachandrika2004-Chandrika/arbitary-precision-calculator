#ifndef HEADER_H
#define HEADER_H


#include <stdio.h>
#include <stdlib.h>


typedef struct Node
{
    int data;
    struct Node * prev;
    struct Node * next;
}Node;


Node* trim_zeros(Node* head);
int read_and_validate(int args, char *argv[]);
Node* build_list_from_string(char *str);
Node* createNode(int value);
void append(Node** head, int value);
void print_list(Node* head);
Node* get_tail(Node* head);
Node* add_lists(Node* num1, Node* num2);
Node* subtract_lists(Node* num1, Node* num2);
Node* multiply_lists(Node* num1, Node* num2);
Node* divide_lists(Node* num1, Node* num2);
void free_list(Node* head);
int compare_lists(Node* num1, Node* num2);




#endif