#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/wait.h>
#include <fcntl.h>
#include <stdlib.h>
#define SIZE 5
#define BUFFER 1024

// -------- 1. UNIDIRECTIONAL PIPE --------

void unidirectional_pipe()
{
    int fd[2];
    pipe(fd);
    if (fork() > 0)
    { // Parent
        close(fd[0]);
        int data[SIZE] = {1, 2, 3, 4, 5};
        printf("Parent sending data:\n");
        for (int i = 0; i < SIZE; i++)
            printf("%d ", data[i]);
        write(fd[1], data, sizeof(data));
        close(fd[1]);
        wait(NULL);
    }
    else
    { // Child
        close(fd[1]);
        int data[SIZE];
        read(fd[0], data, sizeof(data));
        printf("\nChild received data:\n");
        for (int i = 0; i < SIZE; i++)
            printf("%d ", data[i]);
        close(fd[0]);
    }
}
// -------- 2. BIDIRECTIONAL PIPE --------
void bidirectional_pipe()
{
    int p1[2], p2[2];
    pipe(p1);
    pipe(p2);
    if (fork() > 0)
    { // Parent
        close(p1[0]);
        close(p2[1]);
        int data[3] = {2, 4, 6};
        printf("\nParent sends:\n");
        for (int i = 0; i < 3; i++)
            printf("%d ", data[i]);
        write(p1[1], data, sizeof(data));
        int result[3];
        read(p2[0], result, sizeof(result));
        printf("\nParent received processed data:\n");
        for (int i = 0; i < 3; i++)
            printf("%d ", result[i]);
        close(p1[1]);
        close(p2[0]);
        wait(NULL);
    }
    else
    { // Child
        close(p1[1]);
        close(p2[0]);
        int data[3];
        read(p1[0], data, sizeof(data));
        for (int i = 0; i < 3; i++)
            data[i] = data[i] * 2;
        write(p2[1], data, sizeof(data));
        close(p1[0]);
        close(p2[1]);
    }
}
// -------- 3. FILE TRANSFER --------
void file_transfer()
{
    int fd[2];
    pipe(fd);
    if (fork() > 0)
    { // Parent
        close(fd[0]);
        int file = open("input.txt", O_RDONLY);
        if (file < 0)
        {
            printf("Error opening input file\n");
            return;
        }
        char buffer[BUFFER];
        int n;
        while ((n = read(file, buffer, BUFFER)) > 0)
            write(fd[1], buffer, n);
        close(file);
        close(fd[1]);
        wait(NULL);
    }
    else
    { // Child
        close(fd[1]);
        int file = open("output.txt", O_CREAT | O_WRONLY | O_TRUNC, 0666);
        char buffer[BUFFER];
        int n;
        while ((n = read(fd[0], buffer, BUFFER)) > 0)
            write(file, buffer, n);
        printf("\nFile transferred successfully!\n");
        close(file);
        close(fd[0]);
    }
}
// -------- 4. FOOD ORDER SYSTEM (EXTRA) --------
void food_system()
{
    int p1[2], p2[2];
    pipe(p1);
    pipe(p2);
    if (fork() > 0)
    { // Customer
        close(p1[0]);
        close(p2[1]);
        while (1)
        {
            int choice;
            printf("\n--- Food Menu ---\n");
            printf("1. Pizza (200)\n2. Burger (100)\n3. Exit\n");
            printf("Enter choice: ");
            scanf("%d", &choice);
            write(p1[1], &choice, sizeof(choice));
            if (choice == 3)
                break;
            char response[100];
            read(p2[0], response, sizeof(response));
            printf("Restaurant: %s\n", response);
        }
        close(p1[1]);
        close(p2[0]);
        wait(NULL);
    }
    else
    { // Restaurant
        close(p1[1]);
        close(p2[0]);
        int total = 0;
        while (1)
        {
            int choice;
            read(p1[0], &choice, sizeof(choice));
            if (choice == 3)
                break;
            char response[100];
            if (choice == 1)
            {
                total += 200;
                sprintf(response, "Pizza added! Total = %d", total);
            }
            else if (choice == 2)
            {
                total += 100;
                sprintf(response, "Burger added! Total = %d", total);
            }
            else
            {
                strcpy(response, "Invalid choice");
            }
            write(p2[1], response, sizeof(response));
        }
        close(p1[0]);
        close(p2[1]);
    }
}
// -------- MAIN MENU --------
int main()
{
    int choice;
    while (1)
    {
        printf("\n===== IPC ASSIGNMENT MENU =====\n");
        printf("1. Unidirectional Pipe\n");
        printf("2. Bidirectional Pipe\n");
        printf("3. File Transfer\n");
        printf("4. Food Ordering System\n");
        printf("5. Exit\n");
        printf("Enter choice: ");
        scanf("%d", &choice);
        switch (choice)
        {
        case 1:
            unidirectional_pipe();
            break;
        case 2:
            bidirectional_pipe();
            break;
        case 3:
            file_transfer();
            break;
        case 4:
            food_system();
            break;
        case 5:
            exit(0);
        default:
            printf("Invalid choice\n");
        }
    }
}
