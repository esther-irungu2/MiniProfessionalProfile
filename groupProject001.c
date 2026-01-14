#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 50


struct Profile {
    char name[50];
    char email[50];
    char skill[50];
    int experience;
};


void addProfile(struct Profile profiles[], int *count);
void viewProfile(struct Profile profiles[], int count);
void saveToFile(struct Profile profiles[], int count);
void loadFromFile(struct Profile profiles[], int *count);


int main(){
   struct Profile profiles[MAX];
   int choice, count = 0;

   loadFromFile(profiles, &count);

   while(1) {
      printf("\n==== Mini Professional Profile System ====\n");
      printf("1. Create Profile\n");
      printf("2. View Profiles\n");
      printf("3. Exit\n");
      printf("Enter your choice: ");
      scanf("%d", &choice);
      getchar();


      switch(choice) {
          case 1:
              addProfile(profiles, &count);
              break;
          case 2:
              viewProfile(profiles, count);
              break;
          case 3:
              saveToFile(profiles, count);
              printf("Exiting program... Goodbye!\n");
              exit(0);
          default:
              printf("Invalid choice! Please try again.\n");
      }
   }

   return 0;

}



void addProfile(struct Profile profiles[], int *count) {
    if (*count >= MAX ) {
        printf("Profile limit reached!\n");
        return;
    }

    printf("\n Enter Name: \n");
    fgets(profiles[*count].name, 50, stdin);
    profiles[*count].name[strcspn(profiles[*count].name, "\n")] = 0;


    printf("Enter Email: \n");
    fgets(profiles[*count].email, 50, stdin);
    profiles[*count].email[strcspn(profiles[*count].email, "\n")] = 0;


    printf("Enter Main Skill: \n");
    fgets(profiles[*count].skill, 50, stdin);
    profiles[*count].skill[strcspn(profiles[*count].skill, "\n")]= 0;


    printf("Enter Years of Experience: ");
    scanf("%d", &profiles[*count].experience);
    getchar();

    (*count)++;
    printf("Profile added successfully!\n");

}



void viewProfile(struct Profile profiles[], int count) {
     if (count == 0){
        printf("No profiles available.\n");
        return;
     }

     printf("\n==== Stored Profiles ====\n");
     for(int i=0; i < count; i++){
        printf("\nProfile %d\n", i+1);
        printf("Name: %s\n", profiles[i].name);
        printf("Email: %s\n", profiles[i].email);
        printf("Skill: %s\n", profiles[i].skill);
        printf("Experience: %d years\n", profiles[i].experience);
     }
}


void saveToFile(struct Profile profiles[], int count) {
     FILE *fp = fopen("profiles.txt", "a");
     if (fp == NULL) {
       printf("Error saving file.\n");
       return;
     }

     for (int i=0; i < count; i++){
       fprintf(fp, "%s\n%s\n%s\n%d\n",
          profiles[i].name,
          profiles[i].email,
          profiles[i].skill,
          profiles[i].experience
       );
     }
    fclose(fp);
}


void loadFromFile(struct Profile profiles[], int *count){
     FILE *fp = fopen("profiles.txt", "r");
     if (fp == NULL) {
       return;
     }

       while (fgets(profiles[*count].name, 50, fp)) {
        profiles[*count].name[strcspn(profiles[*count].name, "\n")] = 0;
        fgets(profiles[*count].email, 50, fp);
        profiles[*count].email[strcspn(profiles[*count].email, "\n")] = 0;
        fgets(profiles[*count].skill, 50, fp);
        profiles[*count].skill[strcspn(profiles[*count].skill, "\n")] = 0;
        fscanf(fp, "%d\n", &profiles[*count].experience);
        (*count)++;
    }

    fclose(fp);
}
