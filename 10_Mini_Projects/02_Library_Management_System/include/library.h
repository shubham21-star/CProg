#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include <errno.h>

#define MAX_BOOKS 1000
#define MAX_MEMBERS 1000
#define MAX_LOANS 5000
#define MAX_TRANSACTIONS 5000
#define TITLE_LEN 100
#define NAME_LEN 80
#define AUTHOR_LEN 80
#define CATEGORY_LEN 40
#define PHONE_LEN 20
#define EMAIL_LEN 100
#define DATE_LEN 11
#define DATA_DIR "data"

typedef struct {
    int id;
    char title[TITLE_LEN];
    char author[AUTHOR_LEN];
    char category[CATEGORY_LEN];
    int publicationYear;
    int totalCopies;
    int availableCopies;
    int active;
} Book;

typedef struct {
    int id;
    char name[NAME_LEN];
    char phone[PHONE_LEN];
    char email[EMAIL_LEN];
    char address[120];
    char joinedOn[DATE_LEN];
    int active;
} Member;

typedef struct {
    int id;
    int bookId;
    int memberId;
    char issueDate[DATE_LEN];
    char dueDate[DATE_LEN];
    char returnDate[DATE_LEN];
    double fine;
    int returned;
} Loan;

typedef struct {
    int id;
    char type[24];
    char details[160];
    double amount;
    char date[DATE_LEN];
} Transaction;

extern Book books[MAX_BOOKS];
extern Member members[MAX_MEMBERS];
extern Loan loans[MAX_LOANS];
extern Transaction transactions[MAX_TRANSACTIONS];

extern int bookCount;
extern int memberCount;
extern int loanCount;
extern int transactionCount;

void loadAllData(void);
void saveAllData(void);
void saveBooks(void);
void saveMembers(void);
void saveLoans(void);
void saveTransactions(void);
void loadBooks(void);
void loadMembers(void);
void loadLoans(void);
void loadTransactions(void);

void clearInput(void);
void pauseScreen(void);
int readInt(const char *prompt, int min, int max);
double readDouble(const char *prompt, double min, double max);
void readText(const char *prompt, char *buffer, size_t size);
int readYesNo(const char *prompt);
void todayString(char output[DATE_LEN]);
int validDate(const char *date);
int compareDates(const char *first, const char *second);
int daysBetween(const char *first, const char *second);
void trimNewline(char *text);
void copyText(char *destination, size_t size, const char *source);
int containsIgnoreCase(const char *text, const char *pattern);
void printLine(char character, int count);
void printHeader(const char *title);
void printMoney(double amount);
void logTransaction(const char *type, const char *details, double amount);
int nextBookId(void);
int nextMemberId(void);
int nextLoanId(void);
int nextTransactionId(void);

void booksMenu(void);
void addBook(void);
void listBooks(void);
void searchBooks(void);
void updateBook(void);
void deleteBook(void);
void sortBooksByTitle(void);
void sortBooksByAuthor(void);
void showBookDetails(void);
int findBookIndex(int id);
void bookInventoryReport(void);
void lowStockReport(void);

void membersMenu(void);
void addMember(void);
void listMembers(void);
void searchMembers(void);
void updateMember(void);
void deactivateMember(void);
void showMemberDetails(void);
int findMemberIndex(int id);
void memberLoanHistory(void);

void loansMenu(void);
void issueBook(void);
void returnBook(void);
void listActiveLoans(void);
void listAllLoans(void);
void renewLoan(void);
void loanSearch(void);
int activeLoanCountForMember(int memberId);
int activeLoanCountForBook(int bookId);
double calculateFine(const Loan *loan, const char *returnDate);
void overdueReport(void);

void reportsMenu(void);
void dashboardReport(void);
void popularBooksReport(void);
void memberActivityReport(void);
void financialReport(void);
void categoryReport(void);
void yearlySummaryReport(void);

void backupMenu(void);
void createBackup(void);
void restoreInstructions(void);
void exportBooksCsv(void);
void exportMembersCsv(void);
void exportLoansCsv(void);

void seedDemoData(void);
void runMainMenu(void);

#endif
