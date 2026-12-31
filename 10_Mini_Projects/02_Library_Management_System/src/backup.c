#include "library.h"

static int copyFile(const char *sourcePath, const char *destinationPath) {
    FILE *source = fopen(sourcePath, "rb");
    if (source == NULL) return 0;

    FILE *destination = fopen(destinationPath, "wb");
    if (destination == NULL) {
        fclose(source);
        return 0;
    }

    unsigned char buffer[4096];
    size_t bytes;
    int success = 1;

    while ((bytes = fread(buffer, 1, sizeof(buffer), source)) > 0) {
        if (fwrite(buffer, 1, bytes, destination) != bytes) {
            success = 0;
            break;
        }
    }

    if (ferror(source)) success = 0;
    fclose(source);
    fclose(destination);
    return success;
}

void createBackup(void) {
    printHeader("CREATE DATA BACKUP");
#ifdef _WIN32
    system("if not exist backups mkdir backups");
#else
    system("mkdir -p backups");
#endif

    char date[DATE_LEN];
    todayString(date);
    char folder[80];
    snprintf(folder, sizeof(folder), "backups/backup_%s", date);
#ifdef _WIN32
    char command[120];
    snprintf(command, sizeof(command), "if not exist \"%s\" mkdir \"%s\"",
             folder, folder);
    system(command);
#else
    char command[120];
    snprintf(command, sizeof(command), "mkdir -p \"%s\"", folder);
    system(command);
#endif

    const char *names[] = {
        "books.dat", "members.dat", "loans.dat", "transactions.dat"
    };
    int success = 0;

    for (int i = 0; i < 4; i++) {
        char from[100];
        char to[160];
        snprintf(from, sizeof(from), "data/%s", names[i]);
        snprintf(to, sizeof(to), "%s/%s", folder, names[i]);
        if (copyFile(from, to)) {
            printf("Backed up: %s\n", names[i]);
            success++;
        } else {
            printf("Skipped or failed: %s\n", names[i]);
        }
    }

    printf("\nBackup completed: %d of 4 data files copied.\n", success);
    printf("Backup folder: %s\n", folder);
}

void restoreInstructions(void) {
    printHeader("RESTORE BACKUP");
    printf("This project stores records in binary files under the data folder.\n");
    printf("To restore a backup safely:\n\n");
    printf("1. Close the Library Management System.\n");
    printf("2. Copy the required backup files from backups/backup_DATE.\n");
    printf("3. Paste them into the data folder.\n");
    printf("4. Replace the existing files when Windows asks.\n");
    printf("5. Start the application again.\n\n");
    printf("Keep a copy of the current data folder before restoring.\n");
}

static void csvField(FILE *file, const char *value) {
    fputc('"', file);
    for (const char *p = value; *p; p++) {
        if (*p == '"') fputc('"', file);
        fputc(*p, file);
    }
    fputc('"', file);
}

void exportBooksCsv(void) {
    FILE *file = fopen("books_export.csv", "w");
    if (file == NULL) {
        printf("Could not create CSV file.\n");
        return;
    }

    fprintf(file, "ID,Title,Author,Category,Year,TotalCopies,AvailableCopies\n");
    for (int i = 0; i < bookCount; i++) {
        if (!books[i].active) continue;
        fprintf(file, "%d,", books[i].id);
        csvField(file, books[i].title);
        fputc(',', file);
        csvField(file, books[i].author);
        fputc(',', file);
        csvField(file, books[i].category);
        fprintf(file, ",%d,%d,%d\n", books[i].publicationYear,
                books[i].totalCopies, books[i].availableCopies);
    }

    fclose(file);
    printf("Book records exported to books_export.csv\n");
}

void exportMembersCsv(void) {
    FILE *file = fopen("members_export.csv", "w");
    if (file == NULL) {
        printf("Could not create CSV file.\n");
        return;
    }

    fprintf(file, "ID,Name,Phone,Email,Address,JoinedOn\n");
    for (int i = 0; i < memberCount; i++) {
        if (!members[i].active) continue;
        fprintf(file, "%d,", members[i].id);
        csvField(file, members[i].name);
        fputc(',', file);
        csvField(file, members[i].phone);
        fputc(',', file);
        csvField(file, members[i].email);
        fputc(',', file);
        csvField(file, members[i].address);
        fprintf(file, ",%s\n", members[i].joinedOn);
    }

    fclose(file);
    printf("Member records exported to members_export.csv\n");
}

void exportLoansCsv(void) {
    FILE *file = fopen("loans_export.csv", "w");
    if (file == NULL) {
        printf("Could not create CSV file.\n");
        return;
    }

    fprintf(file, "LoanID,BookID,MemberID,IssueDate,DueDate,ReturnDate,Fine,Returned\n");
    for (int i = 0; i < loanCount; i++) {
        fprintf(file, "%d,%d,%d,%s,%s,%s,%.2f,%d\n",
                loans[i].id, loans[i].bookId, loans[i].memberId,
                loans[i].issueDate, loans[i].dueDate,
                loans[i].returnDate, loans[i].fine, loans[i].returned);
    }

    fclose(file);
    printf("Loan records exported to loans_export.csv\n");
}

void backupMenu(void) {
    int choice;
    do {
        printHeader("BACKUP AND EXPORT");
        printf("1. Create data backup\n");
        printf("2. Restore instructions\n");
        printf("3. Export books to CSV\n");
        printf("4. Export members to CSV\n");
        printf("5. Export loans to CSV\n");
        printf("0. Back to main menu\n");
        choice = readInt("Enter choice: ", 0, 5);

        switch (choice) {
            case 1: createBackup(); break;
            case 2: restoreInstructions(); break;
            case 3: exportBooksCsv(); break;
            case 4: exportMembersCsv(); break;
            case 5: exportLoansCsv(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
