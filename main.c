#include <stdio.h>
#include "book.h"

int main()
{
    int choice;
    int book_id, copies, student_id;
    char title[50], author[50];

    // Load saved books when program starts
    loadBooksFromFile();

    while (1)
    {
        printf("\n===== LIBRARY MANAGEMENT SYSTEM =====\n");
        printf("1. Add Book\n");
        printf("2. Issue Book\n");
        printf("3. Return Book\n");
        printf("4. Delete Book\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice)
        {
            case 1:
                printf("Enter Book ID: ");
                scanf("%d", &book_id);

                printf("Enter Book Title: ");
                scanf("%s", title);

                printf("Enter Author Name: ");
                scanf("%s", author);

                printf("Enter Number of Copies: ");
                scanf("%d", &copies);

                addBook(book_id, title, author, copies);
                break;

            case 2:
                printf("Enter Book ID: ");
                scanf("%d", &book_id);

                printf("Enter Student ID: ");
                scanf("%d", &student_id);

                issueBook(book_id, student_id);
                break;

            case 3:
                printf("Enter Book ID: ");
                scanf("%d", &book_id);

                returnBook(book_id);
                break;

            case 4:
                printf("Enter Book ID: ");
                scanf("%d", &book_id);

                deleteBook(book_id);
                break;

            case 5:
                // Save data before exiting
                saveBooksToFile();
                printf("Exiting program. Data saved.\n");
                return 0;

            default:
                printf("Invalid choice. Try again.\n");
        }
    }
}
