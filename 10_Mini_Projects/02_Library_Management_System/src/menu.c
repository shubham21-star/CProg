#include "library.h"

static void showWelcome(void) {
    printLine('*', 72);
    printf("                 LIBRARY MANAGEMENT SYSTEM\n");
    printf("                     C Programming Project\n");
    printLine('*', 72);
    printf("Manage books, members, loans, returns and reports.\n\n");
}

static void showMainMenu(void) {
    printHeader("MAIN MENU");
    printf("1. Book management\n");
    printf("2. Member management\n");
    printf("3. Issue and return books\n");
    printf("4. Reports and dashboard\n");
    printf("5. Backup and CSV export\n");
    printf("6. Insert demo data\n");
    printf("7. Save all records\n");
    printf("0. Exit application\n");
}

void runMainMenu(void) {
    int choice;
    showWelcome();

    do {
        showMainMenu();
        choice = readInt("Enter your choice: ", 0, 7);

        switch (choice) {
            case 1:
                booksMenu();
                break;
            case 2:
                membersMenu();
                break;
            case 3:
                loansMenu();
                break;
            case 4:
                reportsMenu();
                break;
            case 5:
                backupMenu();
                break;
            case 6:
                seedDemoData();
                pauseScreen();
                break;
            case 7:
                saveAllData();
                printf("All records saved successfully.\n");
                pauseScreen();
                break;
            case 0:
                saveAllData();
                printf("Data saved. Thank you for using LMS.\n");
                break;
        }
    } while (choice != 0);
}
