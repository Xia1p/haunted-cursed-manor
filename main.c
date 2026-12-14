#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <time.h>
#include "header.h"
#include <unistd.h>

Player *p;
int subchoice;
int main() {


    srand(time(NULL));
    Room rooms=0;
    char tempAns[20],subChoice;

    int choice,inspect;

    printHeader("CURSED MANOR");

    do{

        displayMenu();
        choice = choices("\nChoice: ");

        if(choice==0){
            printf("Program Terminated!");
            break;
        }

        switch (choice) {
            case 1:
                 p = malloc(sizeof(Player));

                if (p == NULL) {
                    printf("Memory allocation failed!");
                    return 1;
                }
                *p = (Player){0};
                p->lives=3;
                do{
                    printf("\nEnter your name: ");
                    if (fgets(p->name, sizeof(p->name), stdin) != NULL) {
                        p->name[strcspn(p->name, "\n")] = '\0';
                    }
                }while(strlen(p->name)==0);


                printf("\n========================================\n  Welcome to the haunted house %s\n========================================",p->name);
                displayStatus(p);
                subchoice=startGame();
                if(subchoice==0){
                    free(p);
                    p = NULL;
                    break;
                }
                subchoice=survivalRules();
                if(subchoice==0){
                    free(p);
                    p = NULL;
                    break;
                }
                printHeader("STORY");
                printf("\n[1] Read the Story\n[2] Skip Story and Begin\n[0] Return to Main Menu \n");
                subchoice=choices("\nChoice: ");

                if(subchoice==0){
                    free(p);
                    p = NULL;
                    break;
                }

                switch (subchoice){
                    case 1: story();
                            break;
                    case 2: break;
                    default: printf("Invalid Choice!");
                            break;
                }

                subchoice=choices("Press any number to enter the house.");

                printHeader("CURSED MANOR");
             do{
                showMap(p);
                rooms=displayRooms();
                displayStatus(p);


                if(rooms==0)
                    break;

                switch(rooms) {
                    case KITCHEN:
                        typewriter("\n\tYOU ENTER THE KITCHEN...\n");

                        do{
                            if(isgameOver(p))
                                break;
                            printf("\n");
                            ghost();
                            inspect=kitchen();
                        }while(inspect!=0);

                        break;

                    case GARAGE:
                        typewriter("\n\tYOU ENTER THE GARAGE...\n");
                        do{
                            printf("\n");
                            ghost();
                            inspect=garage();
                            if(isgameOver(p))
                                break;
                        }while(inspect!=0);

                        break;

                    case BEDROOM:
                        typewriter("\n\tYOU ENTER THE BEDROOM...\n");
                        do{
                            printf("\n");
                            ghost();
                            inspect=bedroom();
                            if(isgameOver(p))
                                break;
                        }while(inspect!=0);
                        break;

                    case BATHROOM:
                        printf("\n");
                        if(p->bathroomKey==1){
                            typewriter("\n\tYOU ENTER THE BATHROOM...\n\n");
                            do{
                                ghost();
                                inspect=bathroom();
                                if (p->ending[0] != '\0')
                                    break;
                                if(isgameOver(p))
                                    break;
                                }while(inspect!=0);
                                if (p->ending[0] != '\0')
                                    break;
                            } else {
                                printf("The Bathroom is locked you need a key!\n");
                            }

                        break;

                    case BASEMENT:
                        do{
                            riddle();
                            fgets(tempAns,sizeof(tempAns),stdin);
                            tempAns[strcspn(tempAns, "\r\n")] = '\0';

                            char *ptr = tempAns;
                            while (*ptr != '\0') {
                                *ptr = (char)toupper(*ptr);
                                ptr++;
                            }

                            strcpy(p->answer,tempAns);

                            if(strcmp(p->answer,"LOCK")==0){
                                printf("Correct! Basement [Unlock]\n");
                                basement();
                                break;
                            } else {
                                p->lives--;
                                displayStatus(p);
                                 if(isgameOver(p)){
                                    break;
                                }
                                printf("Wrong answer!\nType y to try again or x to exit...  ");
                               scanf(" %c",&subChoice);

                               int ch;
                                while ((ch = getchar()) != '\n' && ch != EOF) {
                        /* clear leftover characters on that line */
                                }
                            }
                            }while(subChoice=='y' || subChoice=='Y');


                        break;
                    case SECRET_ROOM: printf("The secret room is hidden. Explore other rooms to find it.\n");
                        break;

                    default:
                        printf("Invalid room choice!");
                }
                 if(isgameOver(p)){
                    break;
                }
                if (isgameOver(p) || p->ending[0] != '\0')
                    break;

            }while(rooms!=0);

            if (isgameOver(p)) {
                strcpy(p->ending, "DIED");
                printf("\n\tGAME OVER!\n");
            }

            if (p->ending[0] != '\0') {
                saveResult();
            }

                free(p);
                p = NULL;
                break;
            case 2: instructions();
                break;
            case 3: story();
                break;
            case 4: viewResults();
                break;
            default: printf("Invalid choice!");
        }
    }while(choice!=0);

    return 0;
}

