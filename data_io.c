#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct person_details {
    char name[100];
    int age;
    float height;
    float weight;
    char hometown[100];
};

void print_person_details(struct person_details *pd, int count);

int main(void) {
    FILE *f = NULL;

    if(!(f = fopen("./people-data.txt", "r"))) {
        perror("fopen");
        exit(1);
    }

    char buff[1024] = "\0";
    struct person_details *pd = calloc(100, sizeof(struct person_details));
    int count = 0;

    while(fgets(buff, 1024, f)) {
        strcpy(pd[count].name, strtok(buff, " "));
        pd[count].age = (int) strtol(strtok(NULL, " "), NULL, 10);
        pd[count].height = strtof(strtok(NULL, " "), NULL);
        pd[count].weight = strtof(strtok(NULL, " "), NULL);
        strcpy(pd[count++].hometown, strtok(NULL, " "));
    }

    struct person_details *new_pd = realloc(pd, --count);

    if(new_pd != NULL) {
        pd = new_pd;
    }
    print_person_details(pd, count);

    fclose(f);
    free(pd);
}

void print_person_details(struct person_details *pd, int count) {
    for(int i=0; i<=count; i++) {
        printf("%s %d %.2f %.2f %s\n", pd[i].name, pd[i].age, pd[i].height,
        pd[i].weight, pd[i].hometown);
    }
}
