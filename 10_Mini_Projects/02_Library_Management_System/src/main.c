#include "library.h"

int main(void) {
    loadAllData();

    printf("Loading Library Management System...\n");
    printf("Books loaded       : %d\n", bookCount);
    printf("Members loaded     : %d\n", memberCount);
    printf("Loan records loaded: %d\n", loanCount);

    runMainMenu();

    return 0;
}
