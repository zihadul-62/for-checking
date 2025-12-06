#include <stdio.h>      // File functions, printf
#include <stdlib.h>     // malloc, realloc, atoi, exit
#include <string.h>     // strtok, strcpy, strcspn

// Structure for CSV row
typedef struct {
    int id;
    char name[50];
    int age;
} Person;

int main() {

    FILE *fp = fopen("data.csv", "r");
    if (fp == NULL) {
        printf("CSV file not found. Creating new one...\n");
        fp = fopen("data.csv", "w");
        fclose(fp);
        fp = fopen("data.csv", "r");
    }

    Person *people = NULL;     // dynamic array (initially empty)
    int count = 0;             // number of rows
    char line[200];            // buffer for each CSV line

    // ********** READ CSV FILE **********
    while (fgets(line, sizeof(line), fp)) {

        line[strcspn(line, "\n")] = '\0';  // remove newline

        // Expand array by 1 row
        people = realloc(people, (count + 1) * sizeof(Person));

        // Split CSV by comma
        char *token = strtok(line, ",");
        people[count].id = atoi(token);

        token = strtok(NULL, ",");
        strcpy(people[count].name, token);

        token = strtok(NULL, ",");
        people[count].age = atoi(token);

        count++;
    }

    fclose(fp);

    // ********** ADD NEW ROW DYNAMICALLY **********
    printf("Enter new person data:\n");

    Person newP;
    printf("ID: ");
    scanf("%d", &newP.id);

    printf("Name: ");
    getchar(); // clear buffer
    fgets(newP.name, sizeof(newP.name), stdin);
    newP.name[strcspn(newP.name, "\n")] = '\0';

    printf("Age: ");
    scanf("%d", &newP.age);

    // Add new row into dynamic array
    people = realloc(people, (count + 1) * sizeof(Person));
    people[count] = newP;
    count++;

    // ********** SAVE BACK TO CSV **********
    fp = fopen("data.csv", "w");

    for (int i = 0; i < count; i++) {
        fprintf(fp, "%d,%s,%d\n", people[i].id, people[i].name, people[i].age);
    }

    fclose(fp);

    // ********** PRINT ALL DATA **********
    printf("\nUpdated CSV Data:\n");
    for (int i = 0; i < count; i++) {
        printf("ID: %d | Name: %s | Age: %d\n",
               people[i].id, people[i].name, people[i].age);
    }

    free(people);  // free memory

    return 0;
}
