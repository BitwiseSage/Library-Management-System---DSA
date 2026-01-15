#ifndef BOOK_H
#define BOOK_H

#define TABLE_SIZE 100

struct waitNode {
	int student_id;
	struct waitNode* next;
};


struct Book {
	int book_id;
	char title[50];
	char author[50];
	int total_copies;
	int available_copies;
	
	struct waitNode* front;
	struct waitNode* rear;
};



int hash(int book_id);

extern struct Book* library[TABLE_SIZE];



void addBook(int book_id , char title [] , char author[] , int no_of_copies);
struct Book* searchBook(int book_id);
void deleteBook(int book_id);
void issueBook(int book_id , int student_id);
void returnBook(int book_id);
void saveBooksToFile();
void loadBooksFromFile();

#endif