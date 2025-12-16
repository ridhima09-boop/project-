//LIBRARY MANAGMENT SYSTEM
#include<stdio.h>
#include<string.h>
struct Book {
    char Title[100];
    char Author[100];
    int BookID;
    int copies;
    int issued;
    int issue_day;
    int issue_month;
    int issue_year;
    int return_day;
    int return_month;
    int return_year;
};
int main() 
{
    printf("-----------------------------------------------Library Management System----------------------------------------\n");
    printf("1. Add Book\n");
    printf("2. View Books\n"); 
    printf("3. Search Book\n");
    printf("4. Issue Book\n");
    printf("5. Return Book\n");
    int option; printf("Enter your option: ");
    scanf("%d", &option);
    switch(option) {
        case 1: {
            struct Book new_book;
            printf("Enter Book Title(use _ for spaces): ");
            scanf("%s", new_book.Title);
            printf("Enter Book Author(use _ for spaces): ");
            scanf("%s", new_book.Author);
            printf("Enter Book ID: ");
            scanf("%d", &new_book.BookID);
            printf("Enter number of copies: ");
            scanf("%d", &new_book.copies);
            new_book.issued = 0;
            new_book.issue_day = 0;
            new_book.issue_month = 0;
            new_book.issue_year = 0;  
            new_book.return_day = 0;
            new_book.return_month = 0;
            new_book.return_year = 0;
            FILE *fp = fopen("books.txt", "a");
            if(fp == NULL) {
                printf("Error opening file.\n");
                break;
            }
            fprintf(fp, "%s %s %d %d %d %d %d %d\n", 
                new_book.Title, 
                new_book.Author, 
                new_book.BookID, 
                new_book.copies, 
                new_book.issued,
                new_book.issue_day,
                new_book.issue_month,
                new_book.issue_year);
                fclose(fp);
                printf("Book added successfully!\n");
                break;
            }
        case 2: {
            FILE *fp = fopen("books.txt", "r");
            if(fp == NULL) {
                printf("No books found.\n");
                break;
            }
            struct Book b;
            while(fscanf(fp, "%s %s %d %d %d %d %d %d", b.Title, b.Author, &b.BookID, &b.copies, &b.issued, &b.issue_day, &b.issue_month, &b.issue_year) == 8) {
                printf("Title: %s\n", b.Title);
                printf("Author: %s\n", b.Author);
                printf("BookID: %d\n", b.BookID);
                printf("Copies: %d\n", b.copies);
                printf("Issued: %d\n", b.issued);
                if(b.issue_day == 0 && b.issue_month == 0 && b.issue_year == 0) {
                    printf("Issue Date: Not issued yet.\n");
                }
                else {
                    printf("Issue Date: %02d-%02d-%04d\n", b.issue_day, b.issue_month, b.issue_year);
                }
                printf("\n");
            }
            fclose(fp);
            break;
        }
        case 3: {
            int SearchID;
            printf("Enter Book ID to search: ");
            scanf("%d", &SearchID);
            FILE *fp = fopen("books.txt", "r");
            if(fp == NULL) {
                printf("No books found.\n");
                break;
            }
            struct Book b;
            int found = 0;
            while(fscanf(fp, "%s %s %d %d %d %d %d %d", b.Title, b.Author, &b.BookID, &b.copies, &b.issued, &b.issue_day, &b.issue_month, &b.issue_year) == 8 ){
                if(b.BookID == SearchID) {
                    printf("\n---Book Found---\n");
                    printf("Title: %s\n", b.Title);
                    printf("Author: %s\n", b.Author);
                    printf("Book ID: %d \n", b.BookID);
                    printf("Copies: %d\n", b.copies);
                    printf("Issued: %d\n", b.issued);
                    if(b.issue_day == 0 && b.issue_month == 0 && b.issue_year == 0) {
                        printf("Issue Date: Not issued yet.\n");
                    } else {
                        printf("Issue Date: %02d-%02d-%04d\n", b.issue_day, b.issue_month, b.issue_year);
                    }
                    found = 1;
                    break;
                }
            }
            if(!found) {
                printf("Book not found.\n");
            }
            fclose(fp);
            break;
        }
        case 4:{
            int IssueID;
            printf("Enter Book ID to issue: ");
            scanf("%d", &IssueID);
            FILE *fp = fopen("books.txt", "r");
            if(fp == NULL){
                printf("No book found.\n");
                break;
            }
            FILE *temp = fopen("temp.txt", "w");
            if(temp == NULL){
                printf("Error opening the file\n");
                fclose(fp);
                break;
            }
            struct Book b;
            int found = 0;
            while(fscanf(fp, "%s %s %d %d %d %d %d %d", b.Title, b.Author, &b.BookID, &b.copies, &b.issued, &b.issue_day, &b.issue_month, &b.issue_year) == 8) {
                if(b.BookID == IssueID){
                    found = 1;
                    if(b.copies > 0) {
                        b.copies--;
                        b.issued++;
                        printf("Book issued successfully!\n");
                        printf("Enter issue date (DD MM YYYY): ");
                        scanf("%d %d %d", &b.issue_day, &b.issue_month, &b.issue_year);
                    } else {
                        printf("No copies available to issue.\n");
                    }
                }
                fprintf(temp, "%s %s %d %d %d %d %d %d\n", b.Title, b.Author, b.BookID, b.copies, b.issued, b.issue_day, b.issue_month, b.issue_year);
            }
            fclose(fp);
            fclose(temp);
            remove("books.txt");
            rename("temp.txt", "books.txt");
            if(!found) {
                printf("Book not found.\n");
            }
            break;
        }
        case 5: {
            int ReturnID;
            printf("Enter Book ID to return:");
            scanf("%d", &ReturnID);
            FILE *fp = fopen("books.txt", "r");
            if(fp == NULL){
                printf("No books found.\n");
                break;
            }
            FILE *temp = fopen("temp.txt", "w");
            if(temp == NULL){
                printf("Error opening temp file.\n");
                fclose(fp);
                break;
            }
            struct Book b;
            int found = 0;
            while(fscanf(fp, "%s %s %d %d %d %d %d %d", b.Title, b.Author, &b.BookID, &b.copies, &b.issued,  &b.issue_day, &b.issue_month, &b.issue_year) == 8){
                if(b.BookID == ReturnID){
                    found = 1;
                    if(b.issued > 0) {
                        b.copies++;
                        b.issued--;
                        printf("Book returned successfully\n");
                        printf("Enter return date (DD MM YYYY): ");
                        scanf("%d %d %d", &b.return_day, &b.return_month, &b.return_year);
                        int issueTotal = b.issue_year * 365 + b.issue_month * 30 + b.issue_day;
                        int returnTotal = b.return_year * 365 + b.return_month * 30 + b.return_day;
                        int diff = returnTotal - issueTotal;
                        int fine = 0;
                        if(diff > 14) {
                            fine = (diff - 14) * 5;
                        }
                        printf("Fine: %d rupees\n", fine);
                        b.issue_day = 0;
                        b.issue_month = 0;
                        b.issue_year = 0;
                    }
                    
                } 
                fprintf(temp, "%s %s %d %d %d %d %d %d\n", b.Title, b.Author, b.BookID, b.copies, b.issued, b.issue_day, b.issue_month, b.issue_year);
            }
            fclose(fp);
            fclose(temp);

            remove("books.txt");
            rename("temp.txt", "books.txt");
            if(!found){
                printf("Book not found.\n");
            }
            break; 
        }
    }
    return 0;
}
