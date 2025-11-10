#include <stdio.h>

// Structure to store a date
struct Date {
    int day;
    int month;
    int year;
};

// Function prototypes
void inputDate(struct Date *d);
int isLeapYear(int year);
int julianToGregorian(struct Date d, struct Date *converted);
int gregorianToJulian(struct Date d, struct Date *converted);
void displayDate(struct Date d);

int main() {
    struct Date date, converted;
    int choice;
    char repeat;

    printf("==== Calendar Conversion Program ====\n");

    do {
        printf("\n1. Julian -> Gregorian\n");
        printf("2. Gregorian -> Julian\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 1) {
            printf("\nEnter Julian date:\n");
            inputDate(&date);
            if (julianToGregorian(date, &converted))
                printf("Gregorian Date: ");
            else
                printf("Conversion Error!\n");
        } 
        else if (choice == 2) {
            printf("\nEnter Gregorian date:\n");
            inputDate(&date);
            if (gregorianToJulian(date, &converted))
                printf("Julian Date: ");
            else
                printf("Conversion Error!\n");
        } 
        else {
            printf("Invalid choice!\n");
        }

        displayDate(converted);

        printf("\nDo you want to convert another date? (y/n): ");
        scanf(" %c", &repeat);
    } while (repeat == 'y' || repeat == 'Y');

    printf("\nThank you for using the Calendar Converter!\n");
    return 0;
}

// Function to input a date
void inputDate(struct Date *d) {
    printf("Day: ");
    scanf("%d", &d->day);
    printf("Month: ");
    scanf("%d", &d->month);
    printf("Year: ");
    scanf("%d", &d->year);
}

// Check if a year is leap year (Gregorian rule)
int isLeapYear(int year) {
    if ((year % 400 == 0) || (year % 4 == 0 && year % 100 != 0))
        return 1;
    else
        return 0;
}

// Convert Julian to Gregorian (approximation: +13 days difference for 1900–2100)
int julianToGregorian(struct Date d, struct Date *converted) {
    int daysToAdd = 13; // Difference between Julian and Gregorian in modern times

    converted->day = d.day + daysToAdd;
    converted->month = d.month;
    converted->year = d.year;

    // Adjust overflow of days in month
    int monthDays[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (isLeapYear(converted->year))
        monthDays[2] = 29;

    if (converted->day > monthDays[converted->month]) {
        converted->day -= monthDays[converted->month];
        converted->month++;
        if (converted->month > 12) {
            converted->month = 1;
            converted->year++;
        }
    }

    return 1;
}

// Convert Gregorian to Julian (approximation: -13 days)
int gregorianToJulian(struct Date d, struct Date *converted) {
    int daysToSubtract = 13;

    converted->day = d.day - daysToSubtract;
    converted->month = d.month;
    converted->year = d.year;

    // Adjust for underflow (negative days)
    int monthDays[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    if (isLeapYear(converted->year))
        monthDays[2] = 29;

    while (converted->day <= 0) {
        converted->month--;
        if (converted->month < 1) {
            converted->month = 12;
            converted->year--;
        }
        if (isLeapYear(converted->year))
            monthDays[2] = 29;
        else
            monthDays[2] = 28;

        converted->day += monthDays[converted->month];
    }

    return 1;
}

// Function to display a date
void displayDate(struct Date d) {
    printf("%02d/%02d/%d\n", d.day, d.month, d.year);
}

