#include "library.h"

void dashboardReport(void) {
    printHeader("LIBRARY DASHBOARD");
    int activeBooks = 0;
    int totalCopies = 0;
    int availableCopies = 0;
    int activeMembers = 0;
    int activeLoans = 0;
    int overdueLoans = 0;
    double collectedFines = 0.0;
    char today[DATE_LEN];
    todayString(today);

    for (int i = 0; i < bookCount; i++) {
        if (!books[i].active) continue;
        activeBooks++;
        totalCopies += books[i].totalCopies;
        availableCopies += books[i].availableCopies;
    }

    for (int i = 0; i < memberCount; i++)
        if (members[i].active) activeMembers++;

    for (int i = 0; i < loanCount; i++) {
        if (!loans[i].returned) {
            activeLoans++;
            if (compareDates(loans[i].dueDate, today) < 0)
                overdueLoans++;
        }
        collectedFines += loans[i].fine;
    }

    printf("Date                  : %s\n", today);
    printf("Active book titles    : %d\n", activeBooks);
    printf("Total physical copies : %d\n", totalCopies);
    printf("Available copies      : %d\n", availableCopies);
    printf("Active members        : %d\n", activeMembers);
    printf("Active loans          : %d\n", activeLoans);
    printf("Overdue loans         : %d\n", overdueLoans);
    printf("Recorded fines        : ");
    printMoney(collectedFines);
    printf("\n");
}

void popularBooksReport(void) {
    printHeader("MOST BORROWED BOOKS");
    int counts[MAX_BOOKS] = {0};
    int indexes[MAX_BOOKS];
    int used = 0;

    for (int i = 0; i < bookCount; i++) {
        if (!books[i].active) continue;
        indexes[used] = i;
        used++;
    }

    for (int i = 0; i < loanCount; i++) {
        for (int j = 0; j < used; j++) {
            if (books[indexes[j]].id == loans[i].bookId) {
                counts[j]++;
                break;
            }
        }
    }

    for (int i = 0; i < used - 1; i++) {
        for (int j = 0; j < used - i - 1; j++) {
            if (counts[j] < counts[j + 1]) {
                int tempCount = counts[j];
                counts[j] = counts[j + 1];
                counts[j + 1] = tempCount;
                int tempIndex = indexes[j];
                indexes[j] = indexes[j + 1];
                indexes[j + 1] = tempIndex;
            }
        }
    }

    printf("%-6s %-30s %-20s %-10s\n",
           "RANK", "TITLE", "AUTHOR", "BORROWS");
    int limit = used < 10 ? used : 10;
    for (int i = 0; i < limit; i++) {
        printf("%-6d %-30.30s %-20.20s %-10d\n",
               i + 1, books[indexes[i]].title,
               books[indexes[i]].author, counts[i]);
    }
    if (used == 0) printf("No active books to report.\n");
}

void memberActivityReport(void) {
    printHeader("MEMBER ACTIVITY REPORT");
    printf("%-6s %-24s %-12s %-12s\n",
           "ID", "MEMBER", "TOTAL LOANS", "OPEN LOANS");

    for (int i = 0; i < memberCount; i++) {
        if (!members[i].active) continue;
        int total = 0;
        int open = 0;
        for (int j = 0; j < loanCount; j++) {
            if (loans[j].memberId == members[i].id) {
                total++;
                if (!loans[j].returned) open++;
            }
        }
        printf("%-6d %-24.24s %-12d %-12d\n",
               members[i].id, members[i].name, total, open);
    }
}

void financialReport(void) {
    printHeader("FINE AND TRANSACTION REPORT");
    double total = 0.0;
    double thisYear = 0.0;
    char today[DATE_LEN];
    todayString(today);
    int year = atoi(today);

    printf("%-6s %-14s %-12s %-10s %s\n",
           "ID", "TYPE", "DATE", "AMOUNT", "DETAILS");

    for (int i = 0; i < transactionCount; i++) {
        printf("%-6d %-14.14s %-12s %10.2f %.40s\n",
               transactions[i].id, transactions[i].type,
               transactions[i].date, transactions[i].amount,
               transactions[i].details);
        total += transactions[i].amount;
        if (atoi(transactions[i].date) == year)
            thisYear += transactions[i].amount;
    }

    printf("\nAll recorded amounts : ");
    printMoney(total);
    printf("\nCurrent year amounts : ");
    printMoney(thisYear);
    printf("\n");
}

void categoryReport(void) {
    printHeader("BOOKS BY CATEGORY");
    char categories[MAX_BOOKS][CATEGORY_LEN];
    int counts[MAX_BOOKS] = {0};
    int categoryCount = 0;

    for (int i = 0; i < bookCount; i++) {
        if (!books[i].active) continue;
        int index = -1;
        for (int j = 0; j < categoryCount; j++) {
            if (strcmp(categories[j], books[i].category) == 0) {
                index = j;
                break;
            }
        }
        if (index < 0) {
            index = categoryCount++;
            copyText(categories[index], CATEGORY_LEN, books[i].category);
        }
        counts[index] += books[i].totalCopies;
    }

    printf("%-30s %-15s\n", "CATEGORY", "TOTAL COPIES");
    for (int i = 0; i < categoryCount; i++)
        printf("%-30.30s %-15d\n", categories[i], counts[i]);
}

void yearlySummaryReport(void) {
    printHeader("YEARLY LOAN SUMMARY");
    int year = readInt("Enter year: ", 1900, 2200);
    int issued = 0;
    int returned = 0;
    int overdueReturns = 0;

    for (int i = 0; i < loanCount; i++) {
        if (atoi(loans[i].issueDate) == year) issued++;
        if (loans[i].returned && atoi(loans[i].returnDate) == year) {
            returned++;
            if (compareDates(loans[i].returnDate, loans[i].dueDate) > 0)
                overdueReturns++;
        }
    }

    printf("Year             : %d\n", year);
    printf("Books issued     : %d\n", issued);
    printf("Books returned   : %d\n", returned);
    printf("Late returns     : %d\n", overdueReturns);
}

void reportsMenu(void) {
    int choice;
    do {
        printHeader("REPORTS");
        printf("1. Dashboard\n");
        printf("2. Most borrowed books\n");
        printf("3. Member activity\n");
        printf("4. Fine and transaction report\n");
        printf("5. Category report\n");
        printf("6. Yearly loan summary\n");
        printf("0. Back to main menu\n");
        choice = readInt("Enter choice: ", 0, 6);

        switch (choice) {
            case 1: dashboardReport(); break;
            case 2: popularBooksReport(); break;
            case 3: memberActivityReport(); break;
            case 4: financialReport(); break;
            case 5: categoryReport(); break;
            case 6: yearlySummaryReport(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
