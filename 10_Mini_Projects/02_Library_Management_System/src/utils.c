#include "library.h"

void clearInput(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        /* Discard the rest of the current input line. */
    }
}

void trimNewline(char *text) {
    if (text == NULL) return;
    size_t length = strlen(text);
    while (length > 0 &&
           (text[length - 1] == '\n' || text[length - 1] == '\r')) {
        text[length - 1] = '\0';
        length--;
    }
}

void copyText(char *destination, size_t size, const char *source) {
    if (destination == NULL || size == 0) return;
    if (source == NULL) {
        destination[0] = '\0';
        return;
    }
    snprintf(destination, size, "%s", source);
}

void pauseScreen(void) {
    char buffer[8];
    printf("\nPress Enter to continue...");
    fgets(buffer, sizeof(buffer), stdin);
}

void printLine(char character, int count) {
    for (int i = 0; i < count; i++) putchar(character);
    putchar('\n');
}

void printHeader(const char *title) {
    printLine('=', 72);
    printf("%s\n", title);
    printLine('=', 72);
}

void printMoney(double amount) {
    printf("Rs. %.2f", amount);
}

int readInt(const char *prompt, int min, int max) {
    char line[128];
    char *end;
    long value;

    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            clearerr(stdin);
            continue;
        }
        errno = 0;
        value = strtol(line, &end, 10);
        while (isspace((unsigned char)*end)) end++;

        if (end == line || *end != '\0' || errno == ERANGE) {
            printf("Please enter a valid whole number.\n");
            continue;
        }
        if (value < min || value > max) {
            printf("Enter a value between %d and %d.\n", min, max);
            continue;
        }
        return (int)value;
    }
}

double readDouble(const char *prompt, double min, double max) {
    char line[128];
    char *end;
    double value;

    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof(line), stdin) == NULL) {
            clearerr(stdin);
            continue;
        }
        errno = 0;
        value = strtod(line, &end);
        while (isspace((unsigned char)*end)) end++;

        if (end == line || *end != '\0' || errno == ERANGE) {
            printf("Please enter a valid number.\n");
            continue;
        }
        if (value < min || value > max) {
            printf("Enter a value between %.2f and %.2f.\n", min, max);
            continue;
        }
        return value;
    }
}

void readText(const char *prompt, char *buffer, size_t size) {
    if (buffer == NULL || size == 0) return;

    for (;;) {
        printf("%s", prompt);
        if (fgets(buffer, (int)size, stdin) == NULL) {
            clearerr(stdin);
            buffer[0] = '\0';
            continue;
        }
        trimNewline(buffer);

        if (strlen(buffer) >= size - 1) {
            printf("Input is too long. Please try again.\n");
            clearInput();
            continue;
        }
        if (buffer[0] == '\0') {
            printf("This field cannot be empty.\n");
            continue;
        }
        return;
    }
}

int readYesNo(const char *prompt) {
    char answer[16];

    for (;;) {
        printf("%s (y/n): ", prompt);
        if (fgets(answer, sizeof(answer), stdin) == NULL) {
            clearerr(stdin);
            continue;
        }
        trimNewline(answer);
        if (tolower((unsigned char)answer[0]) == 'y') return 1;
        if (tolower((unsigned char)answer[0]) == 'n') return 0;
        printf("Please answer y or n.\n");
    }
}

int containsIgnoreCase(const char *text, const char *pattern) {
    if (text == NULL || pattern == NULL) return 0;
    if (*pattern == '\0') return 1;

    size_t patternLength = strlen(pattern);
    for (const char *start = text; *start; start++) {
        size_t i = 0;
        while (i < patternLength && start[i] &&
               tolower((unsigned char)start[i]) ==
               tolower((unsigned char)pattern[i])) {
            i++;
        }
        if (i == patternLength) return 1;
    }
    return 0;
}

void todayString(char output[DATE_LEN]) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    if (local == NULL) {
        copyText(output, DATE_LEN, "2000-01-01");
        return;
    }
    strftime(output, DATE_LEN, "%Y-%m-%d", local);
}

int validDate(const char *date) {
    if (date == NULL || strlen(date) != 10) return 0;
    if (date[4] != '-' || date[7] != '-') return 0;

    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)date[i])) return 0;
    }

    int year = atoi(date);
    int month = atoi(date + 5);
    int day = atoi(date + 8);
    if (year < 1900 || year > 2200 || month < 1 || month > 12) return 0;

    int monthDays[] = {31, 28, 31, 30, 31, 30,
                       31, 31, 30, 31, 30, 31};
    int leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    if (leap) monthDays[1] = 29;
    return day >= 1 && day <= monthDays[month - 1];
}

int compareDates(const char *first, const char *second) {
    return strcmp(first, second);
}

int daysBetween(const char *first, const char *second) {
    if (!validDate(first) || !validDate(second)) return 0;

    int y1, m1, d1, y2, m2, d2;
    sscanf(first, "%d-%d-%d", &y1, &m1, &d1);
    sscanf(second, "%d-%d-%d", &y2, &m2, &d2);

    struct tm a = {0};
    struct tm b = {0};
    a.tm_year = y1 - 1900;
    a.tm_mon = m1 - 1;
    a.tm_mday = d1;
    b.tm_year = y2 - 1900;
    b.tm_mon = m2 - 1;
    b.tm_mday = d2;

    time_t ta = mktime(&a);
    time_t tb = mktime(&b);
    if (ta == (time_t)-1 || tb == (time_t)-1) return 0;
    return (int)(difftime(tb, ta) / (60 * 60 * 24));
}

void logTransaction(const char *type, const char *details, double amount) {
    if (transactionCount >= MAX_TRANSACTIONS) {
        printf("Transaction history is full. New log was not saved.\n");
        return;
    }

    Transaction item;
    item.id = nextTransactionId();
    copyText(item.type, sizeof(item.type), type);
    copyText(item.details, sizeof(item.details), details);
    item.amount = amount;
    todayString(item.date);

    transactions[transactionCount++] = item;
    saveTransactions();
}

int nextBookId(void) {
    int largest = 0;
    for (int i = 0; i < bookCount; i++)
        if (books[i].id > largest) largest = books[i].id;
    return largest + 1;
}

int nextMemberId(void) {
    int largest = 0;
    for (int i = 0; i < memberCount; i++)
        if (members[i].id > largest) largest = members[i].id;
    return largest + 1;
}

int nextLoanId(void) {
    int largest = 0;
    for (int i = 0; i < loanCount; i++)
        if (loans[i].id > largest) largest = loans[i].id;
    return largest + 1;
}

int nextTransactionId(void) {
    int largest = 0;
    for (int i = 0; i < transactionCount; i++)
        if (transactions[i].id > largest) largest = transactions[i].id;
    return largest + 1;
}
