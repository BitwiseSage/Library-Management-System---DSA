#ifndef WAITLIST_H
#define WAITLIST_H

#include "book.h"

void enqueue(struct Book* book , int student_id);
int dequeue(struct Book* book);
int isQueueEmpty(struct Book* book);

#endif