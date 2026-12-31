#include "library.h"

void seedDemoData(void) {
    if (bookCount > 0 || memberCount > 0) {
        printf("Existing records found. Demo data was not inserted.\n");
        return;
    }

    const char *titles[] = {
        "The C Programming Language", "Let Us C",
        "Programming in ANSI C", "Clean Code",
        "The Pragmatic Programmer", "Computer Networks",
        "Operating System Concepts", "Database System Concepts",
        "Introduction to Algorithms", "Data Structures Using C"
    };
    const char *authors[] = {
        "Kernighan and Ritchie", "Yashavant Kanetkar",
        "E Balagurusamy", "Robert C Martin",
        "Andrew Hunt", "Andrew Tanenbaum",
        "Silberschatz", "Abraham Silberschatz",
        "Cormen", "Reema Thareja"
    };
    const char *categories[] = {
        "Programming", "Programming", "Programming", "Software",
        "Software", "Networking", "Computer Science",
        "Database", "Algorithms", "Programming"
    };

    for (int i = 0; i < 10; i++) {
        Book item = {0};
        item.id = nextBookId();
        copyText(item.title, sizeof(item.title), titles[i]);
        copyText(item.author, sizeof(item.author), authors[i]);
        copyText(item.category, sizeof(item.category), categories[i]);
        item.publicationYear = 2010 + i;
        item.totalCopies = 5 + (i % 4);
        item.availableCopies = item.totalCopies;
        item.active = 1;
        books[bookCount++] = item;
    }

    const char *names[] = {
        "Aarav Sharma", "Ananya Verma", "Rahul Singh",
        "Priya Patel", "Rohan Gupta"
    };

    for (int i = 0; i < 5; i++) {
        Member item = {0};
        item.id = nextMemberId();
        copyText(item.name, sizeof(item.name), names[i]);
        snprintf(item.phone, sizeof(item.phone), "90000000%02d", i);
        snprintf(item.email, sizeof(item.email), "student%d@example.com", i + 1);
        copyText(item.address, sizeof(item.address), "Bhopal");
        todayString(item.joinedOn);
        item.active = 1;
        members[memberCount++] = item;
    }

    saveBooks();
    saveMembers();
    logTransaction("DEMO_SEED", "Inserted starter demonstration records", 0.0);
    printf("Demo data inserted: 10 books and 5 members.\n");
}
