#include "header.h"
#include <stdio.h>
#include <string.h>
#include "colours.h"

Node* trim_zeros(Node* head) {
    while (head && head->data == 0 && head->next != NULL) {
        head = head->next;
        head->prev = NULL;
    }
    return head;
}
int read_and_validate(int args, char *argv[]) {

    if (args != 4) 
    {
        printf(BRED"Invalid number of arguments\n"RESET);
        return 1;
    }
    int i = (argv[1][0]== '-' || argv[1][0] == '+')? 1 : 0;
    for(i ; argv[1][i]!='\0';i++)
    {
        if(!(argv[1][i] >= '0' && argv[1][i] <= '9'))
        {
            printf(BRED"Invalid string passed as operand 1\n"RESET);
            return 1; 
        }
        
    }
    
    if (!( argv[2][0] == '+' || argv[2][0] == '-' || argv[2][0] == '*' || argv[2][0] == '/'))
    {
        printf(BRED"Invalid operator is passed\n"RESET);
        return 1;
    } 


    i = (argv[3][0]== '-' || argv[3][0] == '+')? 1 : 0;
    for( i; argv[3][i]!='\0';i++)
    {
        if(!(argv[3][i] >= '0' && argv[3][i] <= '9'))
        {
            printf(BRED"Invalid string passed as operand 2\n"RESET);
            return 1;
        } 
    }
    return 0;
}
Node* build_list_from_string(char *str) {
    Node* head = NULL;
    int i = (str[0] == '-' || str[0] == '+') ? 1 : 0;  // skip sign
    for (; str[i] != '\0'; i++) {
        if (str[i] >= '0' && str[i] <= '9') {
            int digit = str[i] - '0';
            append(&head, digit);
        }
    }
    return head;
}
Node* createNode(int value) {
    Node* newNode = (Node*)malloc(sizeof(Node));
    newNode->data = value;
    newNode->prev = NULL;
    newNode->next = NULL;
    return newNode;
}
void append(Node** head, int value) {
    Node* newNode = createNode(value);
    if (*head == NULL) 
    {
        *head = newNode;
        return;
    }
    Node* temp = *head;
    while (temp->next != NULL) 
    temp = temp->next;
    temp->next = newNode;
    newNode->prev = temp;
}
void print_list(Node* head) {
    if (head == NULL) {
        printf("NULL\n");
        return;
    }

    Node* temp = head;
    while (temp != NULL) {
        printf("%d", temp->data);
        if (temp->next != NULL) {
            printf(MAGENTA "<-->" RESET);
        }
        temp = temp->next;
    }
    printf(BBLUE "<- tail\n" RESET);
}
Node* get_tail(Node* head) {
    if (head == NULL) 
    {
        return NULL;
    }
    Node* temp = head;
    while (temp->next != NULL) 
    {
        temp = temp->next;
    }
    return temp;
}
Node* add_lists(Node* num1, Node* num2) {
    Node* tail1 = get_tail(num1);
    Node* tail2 = get_tail(num2);
    Node* result = NULL;

    int carry = 0;
    while (tail1 != NULL || tail2 != NULL || carry > 0) 
    {
       int d1, d2;

       // Get digit from num1
       (tail1 != NULL)?(d1 = tail1->data):(d1 = 0);

       // Get digit from num2
       (tail2 != NULL)?(d2 = tail2->data):(d2 = 0);

       // Add digits + carry
       int sum = d1 + d2 + carry;

       // Update carry
       if (sum >= 10) carry = sum / 10;
       else carry = 0;

       // Current digit
       int digit = sum % 10;

       // Prepend to result
       Node* newNode = createNode(digit);
       newNode->next = result;

       if (result != NULL) 
       {
          result->prev = newNode;
       }

      result = newNode;

      // Move left
      if (tail1 != NULL) 
      {
        tail1 = tail1->prev;
      }

      if (tail2 != NULL) 
      {
        tail2 = tail2->prev;
      }

    }

     return result;
}
Node* subtract_lists(Node* num1, Node* num2) {
    Node* tail1 = get_tail(num1);
    Node* tail2 = get_tail(num2);
    Node* result = NULL;

    int borrow = 0;
    while (tail1 != NULL || tail2 != NULL) {
        int d1 = (tail1 != NULL) ? tail1->data : 0;
        int d2 = (tail2 != NULL) ? tail2->data : 0;

        d1 -= borrow;
        borrow = 0;

        if (d1 < d2) {
            d1 += 10;
            borrow = 1;
        }

        int digit = d1 - d2;

        Node* newNode = createNode(digit);
        newNode->next = result;
        if (result != NULL) result->prev = newNode;
        result = newNode;

        if (tail1 != NULL) tail1 = tail1->prev;
        if (tail2 != NULL) tail2 = tail2->prev;
    }

    return trim_zeros(result);
} 
Node* multiply_lists(Node* num1, Node* num2) {
    //get the tail of 1 or 2 not mandatory here taken 2
    Node* tail2 = get_tail(num2);
    //this is an temporary list
    Node* result = NULL;
    //this variable is used for shifting the values and adding zeros at the end increment
    int shift = 0;

    while (tail2 != NULL) 
    {
        
        int d2 = tail2->data;//suppose tail data = 2
        Node* tail1 = get_tail(num1);
        Node* temp = NULL;//taken another temp variable
        int carry = 0;

        while (tail1 != NULL || carry > 0) //if carry was greater than zero then the tail must consists of data
        {
            int d1;
            if (tail1 != NULL) 
            {
                d1 = tail1->data;//if value is there assign that value to d1=3
            } 
            else 
            {
                d1 = 0;//if no value is there assign zero to it
            }

            int product = d1 * d2 + carry;//now carry is 0 and d1*d2 = 2x3+0 = 6
            carry = product / 10;//carry is an integer now 6/10 = 0
            int digit = product % 10;//digit = 6 % 10 = 6

            Node* newNode = createNode(digit);
            newNode->next = temp;//now we created one node it that new node we added 6
            if (temp != NULL) 
            temp->prev = newNode;
            temp = newNode;

            if (tail1 != NULL) 
            {
                tail1 = tail1->prev;//now move tail1 no previous prosition
            }
        }

        // Add shift (like zeros at the end)
        for (int i = 0; i < shift; i++) 
        {
            append(&temp, 0);//(2x3,space=0) shift times
        }

        result = add_lists(result, temp);//now add them 
        free_list(temp);//free them

        tail2 = tail2->prev;//tail2 move to previous position
        shift++;//increment the shift
    }

    return result;//return the final result
}
Node* divide_lists(Node* num1, Node* num2) {
    // Handle divide by zero
    if (num2 == NULL || (num2->data == 0 && num2->next == NULL)) {
        printf("Error: Division by zero!\n");
        return NULL;
    }

    Node* quotient = NULL;
    Node* remainder = NULL;

    // Traverse dividend digit by digit
    Node* current = num1;
    while (current != NULL) {
        // Bring down next digit
        append(&remainder, current->data);
        remainder = trim_zeros(remainder);

        // Count how many times divisor fits
        int count = 0;
        while (compare_lists(remainder, num2) >= 0) {
            Node* temp = subtract_lists(remainder, num2);
            free_list(remainder);
            remainder = temp;
            count++;
        }

        // Append quotient digit
        append(&quotient, count);

        current = current->next;
    }

    // Normalize quotient
    quotient = trim_zeros(quotient);

    return quotient;
}
int compare_lists(Node* num1, Node* num2) {
    // Get lengths
    int len1 = 0, len2 = 0;
    Node* t1 = num1; Node* t2 = num2;
    while (t1) 
    { 
        len1++; 
        t1 = t1->next; 
    }
    while (t2) 
    { 
        len2++; 
        t2 = t2->next; 
    }

    if (len1 > len2) 
    return 1;
    if (len1 < len2) 
    return -1;

    // If lengths equal, compare digit by digit
    t1 = num1; 
    t2 = num2;
    while (t1 && t2) 
    {
        if (t1->data > t2->data) 
        return 1;
        if (t1->data < t2->data) 
        return -1;
        t1 = t1->next; 
        t2 = t2->next;
    }
    return 0; // equal
}
void free_list(Node* head) {
    while (head) {
        Node* temp = head;
        head = head->next;
        free(temp);
    }
}












