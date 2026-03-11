#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "header.h"
#include "colours.h"
#include <unistd.h> 
void case_addition(Node* num1, Node* num2, char sign1, char sign2, Node** result, int* result_sign) {
    *result = NULL;
    *result_sign = +1;

    if (sign1 == '-' && sign2 == '-') 
    {
        *result = add_lists(num1, num2);
        *result_sign = -1;
    } 
    else if (sign1 == '+' && sign2 == '-') 
    {
        int compare = compare_lists(num1, num2);
        if (compare >= 0) 
        {
            *result = subtract_lists(num1, num2);
        } 
        else 
        {
            *result = subtract_lists(num2, num1);
            *result_sign = -1;
        }
    } 
    else if (sign1 == '-' && sign2 == '+') 
    {
        int compare = compare_lists(num2, num1);
        if (compare >= 0) 
        {
            *result = subtract_lists(num2, num1);
        } 
        else 
        {
            *result = subtract_lists(num1, num2);
            *result_sign = -1;
        }
    }
    else  
    {
        *result = add_lists(num1, num2);
    }
}
void case_subtraction(Node* num1, Node* num2, char sign1, char sign2, Node** result, int* result_sign) {
    *result = NULL;
    *result_sign = +1;

    if (sign1 == '-' && sign2 == '-') 
    {
        int compare = compare_lists(num2, num1);
        if (compare >= 0) 
        {
            *result = subtract_lists(num2, num1);
        } 
        else 
        {
            *result = subtract_lists(num1, num2);
            *result_sign = -1;
        }
    } 
    else if (sign1 == '+' && sign2 == '-') 
    {
        *result = add_lists(num1, num2);
    } 
    else if (sign1 == '-' && sign2 == '+') 
    {
        *result = add_lists(num1, num2);
        *result_sign = -1;
    }
    else
    {
           int compare = compare_lists(num1, num2);
           if (compare >= 0) 
           {
              *result = subtract_lists(num1, num2);
           } 
           else 
           {
              *result = subtract_lists(num2, num1);
              *result_sign = -1;
           }
    } 
}

void case_multiplication(Node* num1, Node* num2, char sign1, char sign2, Node** result, int* result_sign) {
    *result = multiply_lists(num1, num2);
    *result_sign = +1;

    if ((sign1 == '+' && sign2 == '-') || (sign1 == '-' && sign2 == '+')) 
    {
        *result_sign = -1;
    }
}
void case_division(Node* num1, Node* num2, char sign1, char sign2, Node** result, int* result_sign) {
    *result = divide_lists(num1, num2);
    *result_sign = +1;

    if ((sign1 == '+' && sign2 == '-') || (sign1 == '-' && sign2 == '+')) {
        *result_sign = -1;
    }
}

int main(int args, char *argv[]) {
    int ret = read_and_validate(args, argv);
    if(ret == 1)
    {
        const char* words[] = {"Operation", "failed", "because", "of", "invalid", "arguments!"};
        int count = sizeof(words) / sizeof(words[0]);

        for (int i = 0; i < count; i++) 
        {
          printf("%s ", words[i]);
          fflush(stdout);   
          sleep(1);        
        }
        printf("\n");         
    }
    else
    {
        Node* num1 = build_list_from_string(argv[1]);
        Node* num2 = build_list_from_string(argv[3]);
        
        
       
        printf("Num1: "BRED"head ->" RESET);
        print_list(num1);
        sleep(1); 
       
        printf("Num2: "BRED "head ->" RESET);
        print_list(num2);
        sleep(1); 

        char* op = argv[2];
        Node* result = NULL;
        int result_sign = 1;

        char sign1 = (argv[1][0] == '-' || argv[1][0] == '+') ? argv[1][0] : '+';
        char sign2 = (argv[3][0] == '-' || argv[3][0] == '+') ? argv[3][0] : '+';

        switch (*op) 
        {
           case '+':
                case_addition(num1, num2, sign1, sign2, &result, &result_sign);
                break;
           case '-':
                case_subtraction(num1, num2, sign1, sign2, &result, &result_sign);
                break;
           case '*':
                case_multiplication(num1, num2, sign1, sign2, &result, &result_sign);
                break;
           case '/':
                case_division(num1, num2, sign1, sign2, &result, &result_sign);
                break;
           default:
                printf("Unknown operator\n");
                return 1;
        }

printf("Performing operation");
for (int i = 0; i < 3; i++) {
    fflush(stdout);   
    sleep(1);
    printf(".");
}
printf("\n");


if (result != NULL) 
{
    result = trim_zeros(result);
    printf("Result: " BRED "head -> " RESET);
    if (result_sign == -1) printf("-");
    print_list(result);
}
            free_list(num1);
            free_list(num2);
            free_list(result);
    
            return 0;
    }
        
}


