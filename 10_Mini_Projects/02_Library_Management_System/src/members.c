#include "library.h"

int findMemberIndex(int id) {
    for (int i = 0; i < memberCount; i++) {
        if (members[i].id == id && members[i].active) return i;
    }
    return -1;
}

static void printMemberRow(const Member *member) {
    printf("%-5d %-24.24s %-16.16s %-30.30s\n",
           member->id, member->name, member->phone, member->email);
}

void addMember(void) {
    printHeader("REGISTER MEMBER");
    if (memberCount >= MAX_MEMBERS) {
        printf("Member storage is full.\n");
        return;
    }

    Member item = {0};
    item.id = nextMemberId();
    readText("Full name: ", item.name, sizeof(item.name));
    readText("Phone number: ", item.phone, sizeof(item.phone));
    readText("Email address: ", item.email, sizeof(item.email));
    readText("Address: ", item.address, sizeof(item.address));
    todayString(item.joinedOn);
    item.active = 1;

    members[memberCount++] = item;
    saveMembers();

    char details[160];
    snprintf(details, sizeof(details), "Registered member ID %d: %s",
             item.id, item.name);
    logTransaction("MEMBER_ADD", details, 0.0);
    printf("Member registered. Member ID: %d\n", item.id);
}

void listMembers(void) {
    printHeader("MEMBER DIRECTORY");
    printf("%-5s %-24s %-16s %-30s\n",
           "ID", "NAME", "PHONE", "EMAIL");
    printLine('-', 80);

    int shown = 0;
    for (int i = 0; i < memberCount; i++) {
        if (members[i].active) {
            printMemberRow(&members[i]);
            shown++;
        }
    }
    printf("\nActive members: %d\n", shown);
}

void searchMembers(void) {
    printHeader("SEARCH MEMBERS");
    printf("1. Search by name\n");
    printf("2. Search by phone\n");
    printf("3. Search by email\n");
    printf("4. Search by member ID\n");
    int choice = readInt("Choose option: ", 1, 4);

    if (choice == 4) {
        showMemberDetails();
        return;
    }

    char query[100];
    readText("Enter search text: ", query, sizeof(query));
    int found = 0;

    for (int i = 0; i < memberCount; i++) {
        if (!members[i].active) continue;
        int match = 0;
        if (choice == 1) match = containsIgnoreCase(members[i].name, query);
        if (choice == 2) match = containsIgnoreCase(members[i].phone, query);
        if (choice == 3) match = containsIgnoreCase(members[i].email, query);
        if (match) {
            printMemberRow(&members[i]);
            found++;
        }
    }
    printf("\n%d matching member(s) found.\n", found);
}

void showMemberDetails(void) {
    int id = readInt("Enter member ID: ", 1, 1000000);
    int index = findMemberIndex(id);
    if (index < 0) {
        printf("Member not found.\n");
        return;
    }

    Member *member = &members[index];
    printHeader("MEMBER DETAILS");
    printf("Member ID : %d\n", member->id);
    printf("Name      : %s\n", member->name);
    printf("Phone     : %s\n", member->phone);
    printf("Email     : %s\n", member->email);
    printf("Address   : %s\n", member->address);
    printf("Joined on : %s\n", member->joinedOn);
    printf("Status    : Active\n");
    printf("Open loans: %d\n", activeLoanCountForMember(member->id));
}

void updateMember(void) {
    printHeader("UPDATE MEMBER");
    int id = readInt("Enter member ID: ", 1, 1000000);
    int index = findMemberIndex(id);
    if (index < 0) {
        printf("Member not found.\n");
        return;
    }

    Member *member = &members[index];
    printf("Update the member details below.\n");
    readText("Full name: ", member->name, sizeof(member->name));
    readText("Phone number: ", member->phone, sizeof(member->phone));
    readText("Email address: ", member->email, sizeof(member->email));
    readText("Address: ", member->address, sizeof(member->address));

    saveMembers();
    logTransaction("MEMBER_UPDATE", "Updated a member record", 0.0);
    printf("Member details updated.\n");
}

void deactivateMember(void) {
    printHeader("DEACTIVATE MEMBER");
    int id = readInt("Enter member ID: ", 1, 1000000);
    int index = findMemberIndex(id);
    if (index < 0) {
        printf("Member not found.\n");
        return;
    }

    if (activeLoanCountForMember(id) > 0) {
        printf("Member has unreturned books. Return them first.\n");
        return;
    }

    printf("Selected member: %s\n", members[index].name);
    if (!readYesNo("Deactivate this member?")) return;

    members[index].active = 0;
    saveMembers();
    logTransaction("MEMBER_OFF", "Deactivated a member account", 0.0);
    printf("Member account deactivated.\n");
}

void memberLoanHistory(void) {
    printHeader("MEMBER LOAN HISTORY");
    int id = readInt("Enter member ID: ", 1, 1000000);
    int memberIndex = findMemberIndex(id);
    if (memberIndex < 0) {
        printf("Member not found.\n");
        return;
    }

    printf("Member: %s\n", members[memberIndex].name);
    printf("%-6s %-8s %-24s %-12s %-12s %-10s\n",
           "LOAN", "BOOK", "TITLE", "ISSUED", "DUE", "STATUS");
    int found = 0;

    for (int i = 0; i < loanCount; i++) {
        if (loans[i].memberId != id) continue;
        int bookIndex = -1;
        for (int j = 0; j < bookCount; j++)
            if (books[j].id == loans[i].bookId) bookIndex = j;

        const char *title = bookIndex >= 0 ? books[bookIndex].title : "Unknown";
        printf("%-6d %-8d %-24.24s %-12s %-12s %-10s\n",
               loans[i].id, loans[i].bookId, title,
               loans[i].issueDate, loans[i].dueDate,
               loans[i].returned ? "Returned" : "Active");
        found++;
    }
    printf("\nTotal loan records: %d\n", found);
}

void membersMenu(void) {
    int choice;
    do {
        printHeader("MEMBER MANAGEMENT");
        printf("1. Register member\n");
        printf("2. List members\n");
        printf("3. Search members\n");
        printf("4. Update member\n");
        printf("5. Deactivate member\n");
        printf("6. Member details\n");
        printf("7. Member loan history\n");
        printf("0. Back to main menu\n");
        choice = readInt("Enter choice: ", 0, 7);

        switch (choice) {
            case 1: addMember(); break;
            case 2: listMembers(); break;
            case 3: searchMembers(); break;
            case 4: updateMember(); break;
            case 5: deactivateMember(); break;
            case 6: showMemberDetails(); break;
            case 7: memberLoanHistory(); break;
        }
        if (choice != 0) pauseScreen();
    } while (choice != 0);
}
