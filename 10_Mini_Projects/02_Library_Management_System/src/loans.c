#include "library.h"

static void addDaysToDate(const char *date, int days, char output[DATE_LEN]) {
    int year, month, day;
    if (!validDate(date) ||
        sscanf(date, "%d-%d-%d", &year, &month, &day) != 3) {
        copyText(output, DATE_LEN, date);
        return;
    }

    struct tm value = {0};
    value.tm_year = year - 1900;
    value.tm_mon = month - 1;
    value.tm_mday = day + days;
    value.tm_isdst = -1;

    time_t result = mktime(&value);
    struct tm *converted = localtime(&result);
    if (converted == NULL) {
        copyText(output, DATE_LEN, date);
        return;
    }
    strftime(output, DATE_LEN, "%Y-%m-%d", converted);
}

int activeLoanCountForMember(int memberId) {
    int count = 0;
    for (int i = 0; i < loanCount; i++)
        if (loans[i].memberId == memberId && !loans[i].returned) count++;
    return count;
}

int activeLoanCountForBook(int bookId) {
    int count = 0;
    for (int i = 0; i < loanCount; i++)
        if (loans[i].bookId == bookId && !loans[i].returned) count++;
    return count;
}

double calculateFine(const Loan *loan, const char *returnDate) {
    int overdueDays = daysBetween(loan->dueDate, returnDate);
    if (overdueDays <= 0) return 0.0;
    return (double)overdueDays * 5.0;
}

void issueBook(void) {
    printHeader("ISSUE BOOK");
    if (loanCount >= MAX_LOANS) {
        printf("Loan storage is full.\n");
        return;
    }

    int memberId = readInt("Member ID: ", 1, 1000000);
    int memberIndex = findMemberIndex(memberId);
    if (memberIndex < 0) {
        printf("Active member not found.\n");
        return;
    }

    if (activeLoanCountForMember(memberId) >= 5) {
        printf("A member can hold a maximum of five active books.\n");
        return;
    }

    int bookId = readInt("Book ID: ", 1, 1000000);
    int bookIndex = findBookIndex(bookId);
    if (bookIndex < 0) {
        printf("Active book not found.\n");
        return;
    }
    if (books[bookIndex].availableCopies <= 0) {
        printf("No copies are currently available.\n");
        return;
    }

    Loan item = {0};
    item.id = nextLoanId();
    item.bookId = bookId;
    item.memberId = memberId;
    todayString(item.issueDate);
    addDaysToDate(item.issueDate, 14, item.dueDate);
    item.returnDate[0] = '\0';
    item.fine = 0.0;
    item.returned = 0;

    loans[loanCount++] = item;
    books[bookIndex].availableCopies--;

    saveLoans();
    saveBooks();

    char details[160];
    snprintf(details, sizeof(details),
             "Loan %d: book %d issued to member %d",
             item.id, bookId, memberId);
    logTransaction("BOOK_ISSUE", details, 0.0);

    printf("\nBook issued successfully.\n");
    printf("Loan ID   : %d\n", item.id);
    printf("Member    : %s\n", members[memberIndex].name);
    printf("Book      : %s\n", books[bookIndex].title);
    printf("Issue date: %s\n", item.issueDate);
    printf("Due date  : %s\n", item.dueDate);
}

void returnBook(void) {
    printHeader("RETURN BOOK");
    int loanId = readInt("Enter loan ID: ", 1, 1000000);
    int loanIndex = -1;

    for (int i = 0; i < loanCount; i++) {
        if (loans[i].id == loanId && !loans[i].returned) {
            loanIndex = i;
            break;
        }
    }

    if (loanIndex < 0) {
        printf("Active loan not found.\n");
        return;
    }

    Loan *loan = &loans[loanIndex];
    char returnedOn[DATE_LEN];
    todayString(returnedOn);
    double fine = calculateFine(loan, returnedOn);

    int bookIndex = -1;
    for (int i = 0; i < bookCount; i++)
        if (books[i].id == loan->bookId) bookIndex = i;

    if (bookIndex >= 0) {
        books[bookIndex].availableCopies++;
        if (books[bookIndex].availableCopies > books[bookIndex].totalCopies)
            books[bookIndex].availableCopies = books[bookIndex].totalCopies;
        saveBooks();
    }

    loan->returned = 1;
    copyText(loan->returnDate, sizeof(loan->returnDate), returnedOn);
    loan->fine = fine;
    saveLoans();

    char details[160];
    snprintf(details, sizeof(details), "Loan %d returned by member %d",
             loan->id, loan->memberId);
    logTransaction("BOOK_RETURN", details, fine);

    printf("Book returned successfully.\n");
    printf("Return date: %s\n", returnedOn);
    printf("Fine due   : ");
    printMoney(fine);
    printf("\n");
}

void listActiveLoans(void) {
    printHeader("ACTIVE LOANS");
    printf("%-6s %-8s %-8s %-12s %-12s\n",
           "LOAN", "BOOK", "MEMBER", "ISSUE DATE", "DUE DATE");
    int found = 0;

    for (int i = 0; i < loanCount; i++) {
        if (loans[i].returned) continue;
        printf("%-6d %-8d %-8d %-12s %-12s\n",
               loans[i].id, loans[i].bookId, loans[i].memberId,
               loans[i].issueDate, loans[i].dueDate);
        found++;
    }
    printf("\nActive loans: %d\n", found);
}

void listAllLoans(void) {
    printHeader("ALL LOAN RECORDS");
    printf("%-6s %-8s %-8s %-12s %-12s %-10s %-9s\n",
           "LOAN", "BOOK", "MEMBER", "ISSUED", "DUE",
           "STATUS", "FINE");
    for (int i = 0; i < loanCount; i++) {
        printf("%-6d %-8d %-8d %-12s %-12s %-10s %8.2f\n",
               loans[i].id, loans[i].bookId, loans[i].memberId,
               loans[i].issueDate, loans[i].dueDate,
               loans[i].returned ? "Returned" : "Active",
               loans[i].fine);
    }
    printf("\nTotal loan records: %d\n", loanCount);
}

void renewLoan(void) {
    printHeader("RENEW LOAN");
    int id = readInt("Enter active loan ID: ", 1, 1000000);
    int index = -1;

    for (int i = 0; i < loanCount; i++)
        if (loans[i].id == id && !loans[i].returned) index = i;

    if (index < 0) {
        printf("Active loan not found.\n");
        return;
    }

    Loan *loan = &loans[index];
    char today[DATE_LEN];
    todayString(today);
    if (compareDates(today, loan->dueDate) > 0) {
        printf("Overdue books cannot be renewed. Return the book first.\n");
        return;
    }

    addDaysToDate(loan->dueDate, 7, loan->dueDate);
    saveLoans();
    logTransaction("LOAN_RENEW", "Renewed a book loan", 0.0);
    printf("Loan renewed. New due date: %s\n", loan->dueDate);
}

void loanSearch(void) {
    printHeader("SEARCH LOANS");
    printf("1. By loan ID\n");
    printf("2. By member ID\n");
    printf("3. By book ID\n");
    int choice = readInt("Choose option: ", 1, 3);
    int id = readInt("Enter ID: ", 1, 1000000);
    int found = 0;

    for (int i = 0; i < loanCount; i++) {
        int match = (choice == 1 && loans[i].id == id) ||
                    (choice == 2 && loans[i].memberId == id) ||
                    (choice == 3 && loans[i].bookId == id);
        if (!match) continue;
        printf("Loan %d | Book %d | Member %d | %s | Due %s | %s\n",
               loans[i].id, loans[i].bookId, loans[i].memberId,
               loans[i].issueDate, loans[i].dueDate,
               loans[i].returned ? "Returned" : "Active");
        found++;
    }
    printf("\n%d matching loan(s).\n", found);
}

void overdueReport(void) {
    printHeader("OVERDUE LOANS");
    char today[DATE_LEN];
    todayString(today);
    int found = 0;

    printf("%-6s %-8s %-8s %-12s %-8s\n",
           "LOAN", "BOOK", "MEMBER", "DUE DATE", "DAYS LATE");
    for (int i = 0; i < loanCount; i++) {
        if (loans[i].returned || compareDates(loans[i].dueDate, today) >= 0)
            continue;
        int days = daysBetween(loans[i].dueDate, today);
        printf("%-6d %-8d %-8d %-12s %-8d\n",
               loans[i].id, loans[i].bookId, loans[i].memberId,
               loans[i].dueDate, days);
        found++;
    }
    printf("\nOverdue loans: %d\n", found);
}

void loansMenu(void) {
    int choice;
    do {
        printHeader("ISSUE AND RETURN");
        printf("1. Issue a book\n");
        printf("2. Return a book\n");
        printf("3. List active loans\n");
        printf("4. List all loan records\n");
        printf("5. Renew a loan\n");
        printf("6. Search loan records\n");
        printf("7. Overdue report\n");
        printf("0. Back to main menu\n");
        choice = readInt("Enter choice: ", 0, 7);

        switch (choice) {
            case 1: issueBook(); break;
            case 2: returnBook(); break;
            case 3: listActiveLoans(); break;
            case 4: listAllLoans(); break;
            case 5: renewLoan(); break;
            case 6: loanSearch(); break;
            case 7: overdueReport(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
