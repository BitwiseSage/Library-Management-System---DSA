#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "book.h"
#include "waitlist.h"


struct Book* library[TABLE_SIZE] = {NULL};


int hash(int book_id)
{
	return book_id % TABLE_SIZE;
}



void addBook(int book_id , char title[] , char author[] , int copies)
{
	int index = hash(book_id);
	
	if (library[index] != NULL)
	{
		printf("A book with id %d already exists\n", book_id);
		return;
	}
	
	struct Book* newBook = (struct Book*)malloc(sizeof(struct Book));
	
	if (newBook == NULL)
	{
		printf("Memory Allocation Failed!\n");
		return;
	}
	
	newBook->book_id = book_id;
	strcpy(newBook->title , title);
	strcpy(newBook->author , author);
	newBook->total_copies = copies;
	newBook->available_copies = copies;
	
	newBook->front = NULL;
	newBook->rear = NULL;
	
	library[index] = newBook;
	
	printf("Book added sucessfully!\n");
}


struct Book* searchBook(int book_id)
{
	int index = hash(book_id);
	
	if (library[index] != NULL && library[index]->book_id == book_id)
	{
		printf("Book found!\n");
		return library[index];
	}
	
	return NULL;
}


void deleteBook(int book_id)
{
	int index = hash(book_id);

	if (library[index] == NULL)
	{
		printf("Book with id %d does not exist\n",book_id);
		return;
	}
	
	free(library[index]);
	library[index] = NULL;
	
	printf("Book deleted sucessfully!\n");
	
}


void issueBook(int book_id , int student_id)
{
	struct Book* book = searchBook(book_id);
	
	if (book == NULL)
	{
		printf("Book with id %d not found\n",book_id);
		return;
	}
	
	if (book->available_copies != 0)
	{
		book->available_copies --;
		printf("Book issued to student %d sucessfully\n", student_id);
	}
	else {
		enqueue(book , student_id);
		printf("No copies available , Student %d added to waitlist of book %d\n", student_id , book_id);
	}
}


void returnBook(int book_id)
{
	struct Book* book = searchBook(book_id);
	
	if (book == NULL)
	{		printf("Book does not exist in our inverntory , please add the book first.\n");
		return;
	}
	
	if (!isQueueEmpty(book))
	{
		int next_student_id = dequeue(book);
		printf("Book returned sucessfully and assigned to waiting student %d\n", next_student_id);
	}
	else {
		book->available_copies++;
		printf("Book returned sucessfully\n");
	}
}


void saveBooksToFile()
{
	FILE *fp = fopen("books.dat","wb");
	if (fp == NULL)
	{
		printf("Error opening the file for saving.\n");
		return;
	}
	
	for (int i=0 ; i<TABLE_SIZE ; i++ )
	{
		if (library[i] != NULL)
		{
			fwrite(library[i] , sizeof(struct Book) , 1 , fp);
		}
	}
	fclose(fp);
}


void loadBooksFromFile()
{
	FILE *fp = fopen("books.dat" , "rb");
	if (fp == NULL)
	{
		printf("File does not exist.\n");
		return;
	}
	
	struct Book temp;
	
	while (fread(&temp , sizeof(struct Book) , 1 , fp))
	{
		int index = hash(temp.book_id);
		
		struct Book* newBook = malloc(sizeof(struct Book));
		
		if (newBook == NULL)
		{
			fclose(fp);
			return;
		}
		
		*newBook = temp;
		newBook->front = NULL;
		newBook->rear = NULL;
		library[index] = newBook;
	}
	
	fclose(fp);

}