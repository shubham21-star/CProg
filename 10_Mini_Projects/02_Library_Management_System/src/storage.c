#include "library.h"

Book books[MAX_BOOKS];
Member members[MAX_MEMBERS];
Loan loans[MAX_LOANS];
Transaction transactions[MAX_TRANSACTIONS];

int bookCount = 0;
int memberCount = 0;
int loanCount = 0;
int transactionCount = 0;

static void ensureDataDirectory(void) {
#ifdef _WIN32
    system("if not exist data mkdir data");
#else
    system("mkdir -p data");
#endif
}

static void loadRecords(const char *path, void *array,
                        size_t recordSize, int *count, int maximum) {
    FILE *file = fopen(path, "rb");
    if (file == NULL) {
        *count = 0;
        return;
    }

    size_t readCount = fread(array, recordSize, (size_t)maximum, file);
    *count = (int)readCount;
    fclose(file);
}

static void saveRecords(const char *path, const void *array,
                        size_t recordSize, int count) {
    FILE *file = fopen(path, "wb");
    if (file == NULL) {
        printf("Could not write %s. Check folder permissions.\n", path);
        return;
    }

    if (count > 0) {
        size_t written = fwrite(array, recordSize, (size_t)count, file);
        if (written != (size_t)count)
            printf("Warning: not all records were written to %s.\n", path);
    }
    fclose(file);
}

void loadBooks(void) {
    loadRecords(DATA_DIR "/books.dat", books, sizeof(Book),
                &bookCount, MAX_BOOKS);
}

void loadMembers(void) {
    loadRecords(DATA_DIR "/members.dat", members, sizeof(Member),
                &memberCount, MAX_MEMBERS);
}

void loadLoans(void) {
    loadRecords(DATA_DIR "/loans.dat", loans, sizeof(Loan),
                &loanCount, MAX_LOANS);
}

void loadTransactions(void) {
    loadRecords(DATA_DIR "/transactions.dat", transactions,
                sizeof(Transaction), &transactionCount,
                MAX_TRANSACTIONS);
}

void saveBooks(void) {
    saveRecords(DATA_DIR "/books.dat", books, sizeof(Book), bookCount);
}

void saveMembers(void) {
    saveRecords(DATA_DIR "/members.dat", members,
                sizeof(Member), memberCount);
}

void saveLoans(void) {
    saveRecords(DATA_DIR "/loans.dat", loans, sizeof(Loan), loanCount);
}

void saveTransactions(void) {
    saveRecords(DATA_DIR "/transactions.dat", transactions,
                sizeof(Transaction), transactionCount);
}

void loadAllData(void) {
    ensureDataDirectory();
    loadBooks();
    loadMembers();
    loadLoans();
    loadTransactions();
}

void saveAllData(void) {
    ensureDataDirectory();
    saveBooks();
    saveMembers();
    saveLoans();
    saveTransactions();
}
