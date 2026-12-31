#include "library.h"

int findBookIndex(int id) {
    for (int i = 0; i < bookCount; i++) {
        if (books[i].id == id && books[i].active) return i;
    }
    return -1;
}

static void printBookRow(const Book *book) {
    printf("%-5d %-25.25s %-19.19s %-14.14s %4d %5d %5d\n",
           book->id, book->title, book->author, book->category,
           book->publicationYear, book->totalCopies,
           book->availableCopies);
}

static void readBookFields(Book *book) {
    readText("Book title: ", book->title, sizeof(book->title));
    readText("Author name: ", book->author, sizeof(book->author));
    readText("Category: ", book->category, sizeof(book->category));
    book->publicationYear = readInt("Publication year: ", 1450, 2200);
}

void addBook(void) {
    printHeader("ADD NEW BOOK");
    if (bookCount >= MAX_BOOKS) {
        printf("Book storage is full.\n");
        return;
    }

    Book item = {0};
    item.id = nextBookId();
    readBookFields(&item);
    item.totalCopies = readInt("Number of copies: ", 1, 10000);
    item.availableCopies = item.totalCopies;
    item.active = 1;

    books[bookCount++] = item;
    saveBooks();

    char details[160];
    snprintf(details, sizeof(details), "Added book ID %d: %s",
             item.id, item.title);
    logTransaction("BOOK_ADD", details, 0.0);
    printf("\nBook added successfully. Book ID: %d\n", item.id);
}

void listBooks(void) {
    printHeader("BOOK CATALOGUE");
    printf("%-5s %-25s %-19s %-14s %4s %5s %5s\n",
           "ID", "TITLE", "AUTHOR", "CATEGORY", "YEAR",
           "TOTAL", "FREE");
    printLine('-', 104);

    int shown = 0;
    for (int i = 0; i < bookCount; i++) {
        if (!books[i].active) continue;
        printBookRow(&books[i]);
        shown++;
    }
    printf("\nActive books: %d\n", shown);
}

void searchBooks(void) {
    printHeader("SEARCH BOOKS");
    printf("1. Search by title\n");
    printf("2. Search by author\n");
    printf("3. Search by category\n");
    printf("4. Search by book ID\n");
    int choice = readInt("Choose search type: ", 1, 4);

    if (choice == 4) {
        int id = readInt("Enter book ID: ", 1, 1000000);
        int index = findBookIndex(id);
        if (index < 0) {
            printf("No active book found with that ID.\n");
            return;
        }
        showBookDetails();
        return;
    }

    char query[100];
    readText("Enter search text: ", query, sizeof(query));
    int found = 0;

    printLine('-', 72);
    for (int i = 0; i < bookCount; i++) {
        if (!books[i].active) continue;
        int match = 0;
        if (choice == 1) match = containsIgnoreCase(books[i].title, query);
        if (choice == 2) match = containsIgnoreCase(books[i].author, query);
        if (choice == 3) match = containsIgnoreCase(books[i].category, query);
        if (match) {
            printBookRow(&books[i]);
            found++;
        }
    }
    printf("\n%d matching book(s) found.\n", found);
}

void showBookDetails(void) {
    int id = readInt("Enter book ID: ", 1, 1000000);
    int index = findBookIndex(id);
    if (index < 0) {
        printf("Book not found.\n");
        return;
    }

    Book *book = &books[index];
    printHeader("BOOK DETAILS");
    printf("Book ID          : %d\n", book->id);
    printf("Title            : %s\n", book->title);
    printf("Author           : %s\n", book->author);
    printf("Category         : %s\n", book->category);
    printf("Publication year : %d\n", book->publicationYear);
    printf("Total copies     : %d\n", book->totalCopies);
    printf("Available copies : %d\n", book->availableCopies);
    printf("Issued copies    : %d\n",
           book->totalCopies - book->availableCopies);
}

void updateBook(void) {
    printHeader("UPDATE BOOK");
    int id = readInt("Enter book ID to update: ", 1, 1000000);
    int index = findBookIndex(id);
    if (index < 0) {
        printf("Book not found.\n");
        return;
    }

    Book *book = &books[index];
    printf("Leave a field unchanged by selecting the current value again.\n");
    printf("Current title: %s\n", book->title);
    readText("New title: ", book->title, sizeof(book->title));
    readText("New author: ", book->author, sizeof(book->author));
    readText("New category: ", book->category, sizeof(book->category));
    book->publicationYear = readInt("New publication year: ", 1450, 2200);

    int issued = book->totalCopies - book->availableCopies;
    int newTotal = readInt("New total copies: ", issued, 10000);
    book->totalCopies = newTotal;
    book->availableCopies = newTotal - issued;

    saveBooks();
    logTransaction("BOOK_UPDATE", "Updated a book record", 0.0);
    printf("Book updated successfully.\n");
}

void deleteBook(void) {
    printHeader("DELETE BOOK");
    int id = readInt("Enter book ID: ", 1, 1000000);
    int index = findBookIndex(id);
    if (index < 0) {
        printf("Book not found.\n");
        return;
    }

    if (activeLoanCountForBook(id) > 0) {
        printf("This book has active loans and cannot be removed.\n");
        return;
    }

    printf("Selected: %s\n", books[index].title);
    if (!readYesNo("Deactivate this book record?")) return;

    books[index].active = 0;
    saveBooks();
    logTransaction("BOOK_DELETE", "Deactivated a book record", 0.0);
    printf("Book record deactivated. Historical loans are preserved.\n");
}

static void swapBooks(int first, int second) {
    Book temporary = books[first];
    books[first] = books[second];
    books[second] = temporary;
}

void sortBooksByTitle(void) {
    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = 0; j < bookCount - i - 1; j++) {
            if (strcmp(books[j].title, books[j + 1].title) > 0)
                swapBooks(j, j + 1);
        }
    }
    saveBooks();
    printf("Books sorted by title.\n");
    listBooks();
}

void sortBooksByAuthor(void) {
    for (int i = 0; i < bookCount - 1; i++) {
        for (int j = 0; j < bookCount - i - 1; j++) {
            int result = strcmp(books[j].author, books[j + 1].author);
            if (result > 0) swapBooks(j, j + 1);
        }
    }
    saveBooks();
    printf("Books sorted by author.\n");
    listBooks();
}

void bookInventoryReport(void) {
    printHeader("BOOK INVENTORY REPORT");
    long total = 0;
    long available = 0;
    long issued = 0;

    for (int i = 0; i < bookCount; i++) {
        if (!books[i].active) continue;
        total += books[i].totalCopies;
        available += books[i].availableCopies;
        issued += books[i].totalCopies - books[i].availableCopies;
    }

    printf("Active book titles : %d\n", bookCount);
    printf("Total copies       : %ld\n", total);
    printf("Available copies   : %ld\n", available);
    printf("Currently issued   : %ld\n", issued);
    if (total > 0)
        printf("Availability       : %.1f%%\n",
               (double)available * 100.0 / (double)total);
}

void lowStockReport(void) {
    printHeader("LOW STOCK BOOKS");
    int threshold = readInt("Show books with copies at or below: ", 0, 10000);
    int found = 0;

    for (int i = 0; i < bookCount; i++) {
        if (books[i].active && books[i].availableCopies <= threshold) {
            printBookRow(&books[i]);
            found++;
        }
    }
    printf("\n%d book(s) matched the stock threshold.\n", found);
}

void booksMenu(void) {
    int choice;
    do {
        printHeader("BOOK MANAGEMENT");
        printf("1. Add book\n");
        printf("2. List all books\n");
        printf("3. Search books\n");
        printf("4. Update book\n");
        printf("5. Deactivate book\n");
        printf("6. Book details\n");
        printf("7. Sort by title\n");
        printf("8. Sort by author\n");
        printf("9. Inventory report\n");
        printf("10. Low stock report\n");
        printf("0. Back to main menu\n");
        choice = readInt("Enter choice: ", 0, 10);

        switch (choice) {
            case 1: addBook(); break;
            case 2: listBooks(); break;
            case 3: searchBooks(); break;
            case 4: updateBook(); break;
            case 5: deleteBook(); break;
            case 6: showBookDetails(); break;
            case 7: sortBooksByTitle(); break;
            case 8: sortBooksByAuthor(); break;
            case 9: bookInventoryReport(); break;
            case 10: lowStockReport(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
