#include<stdio.h>
#include<string.h>
#include "mp3.h"
int main()
{
    int choice;
    char filename[100];
    printf("Enter the filename:");
    scanf(" %[^\n]",filename);
    if(valid(filename))
    {
    printf("\n1.viwe\n");
    printf("2.Edit\n");
    printf("3.Help\n");
    printf("Enter the choise:");
    scanf("%d",&choice);
    printf("\n");
    switch (choice)
    {
    case 1:
    {
        view(filename);
        break;
    }
    case 2:
    {
        edit(filename);
        break;
    }
    case 3:
            help();
            break;
        
        default:
        printf("invalid choice,please try again\n");
    }
    }
}