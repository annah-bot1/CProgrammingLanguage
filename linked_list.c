#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the structures.
struct date {
    int year;
    int month;
    int day;
};

struct student {
    int number;
    char name[10];
    double grade;
    struct date *birthday;
    struct student *next;
};

// Define the necessary functions.
struct student *create_student(int number, char name[], double grade,
                               int year, int month, int day)
{
    struct student *s = malloc(sizeof(struct student));
    s->birthday = malloc(sizeof(struct date));

    s->number = number;
    strcpy(s->name, name);
    s->grade = grade;

    s->birthday->year = year;
    s->birthday->month = month;
    s->birthday->day = day;

    s->next = NULL;

    return s;
}

int main(void)
{
    struct student *head, *second, *third, *fourth;

    // Create the first three students.
    head = create_student(202611111, "Park", 3.42, 2005, 3, 15);
    second = create_student(202622222, "Kim", 4.31, 2004, 11, 2);
    third = create_student(202633333, "Lee", 2.98, 2006, 7, 21);

    // Create and read the fourth student.
    int number, year, month, day;
    char name[10];
    double grade;

    scanf("%d %9s %lf", &number, name, &grade);
    scanf("%d %d %d", &year, &month, &day);

    fourth = create_student(number, name, grade, year, month, day);

    // Construct the linked list.
    head->next = second;
    second->next = third;
    third->next = fourth;
    fourth->next = NULL;

    // Print student information and statistics.
    struct student *p;
    struct student *best = head;
    double total = 0.0;
    int i = 1;

    for (p = head; p != NULL; p = p->next) {
        printf("Student %d: %d %s %.2f %04d-%02d-%02d\n",
               i, p->number, p->name, p->grade,
               p->birthday->year,
               p->birthday->month,
               p->birthday->day);

        total += p->grade;

        if (p->grade > best->grade) {
            best = p;
        }

        i++;
    }

    printf("Total: %.2f\n", total);
    printf("Average: %.2f\n", total / 4.0);
    printf("Best: %s\n", best->name);

    // Free all dynamically allocated memory.
    p = head;
    while (p != NULL) {
        struct student *next = p->next;
        free(p->birthday);
        free(p);
        p = next;
    }

    return 0;
}