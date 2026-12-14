#include <stdio.h>
#include <stdlib.h>
#include "header.h"
#include <unistd.h>
void typewriter(char text[]){

    for(int i=0;text[i]!=0;i++){
        printf("%c",text[i]);
        fflush(stdout);
        usleep(50000);
    }
}
void showMap(Player *p) {
    char n[2][3][10] = {{"Kitchen","Garage","Bedroom"},{"Bathroom","Basement","Secret"}};

    printf("\nMANSION MAP ([X] Visited | [ ] Unvisited)\n\n");
    for (int r = 0; r < 2; r++) {
        printf(" ");
        for (int c = 0; c < 3; c++) {
            printf("%s ", n[r][c]);
            if (p->visited[r][c])
                printf("[X]\t");
            else
                printf("[ ]\t");
        }
        printf("\n");
    }
}

void printHeader(const char *title) {
    printf("\n============================================\n\t\t%s\n============================================\n", title);
}
void lineEffect(char text[],int delay) {
    printf("%s",text);
    usleep(delay);
}
void displayMenu() {
    printf("\n\n[1] Start Game\n[2] How to play \n[3] Story");
    printf("\n[4] View Result\n[0] Exit\n");
}

void displayStatus(Player *p) {
    printf("\n+------------------------------------------+\n");
    printf("Player:%s\tLives:%d\nKey:%d\t\tClues Found: %s",p->name,p->lives,p->bathroomKey,p->cluesFound);
    printf("\n+------------------------------------------+\n");
}

int isgameOver(Player *p) {
    return p->lives <= 0;
}
int startGame(){
    int choice;
    typewriter("You have been invited to spend one night inside a mysterious mansion.\nSurvive until morning and claim the grand prize of:\n\n\t\tPHP 1,000,000\n");
    lineEffect("\nBut remember.",4000);
    typewriter("..");
    lineEffect("\nNot everyone who enters gets out.",4000);
    choice = choices("\n\nPress any number to continue (0 to exit): ");
    return choice;
}

void viewResults() {
    char line[120];
    int count=0;
    FILE *fp = fopen("results.txt","r");


    if (fp == NULL) {
        printHeader("GAME RESULTS");
        printf("  No saved results found yet.\n");
        printf("============================================\n");
        return;
    }
    printHeader("GAME RESULTS");

    while (fgets(line, sizeof(line), fp) != NULL) {
        count++;
        printf("\n%d. %s",count,line);
    }
    printf("\n\nTotal Results: %d\n", count);
    fclose(fp);

}
void saveResult() {

    FILE *fp=fopen("results.txt","a");

    if(fp==NULL) {
        printf("Error opening file!\n");
        return;
    }
    fprintf(fp,"%s-%s\n", p->name,p->ending);
    fclose(fp);

}
int survivalRules() {
    int choice;
    printf("\n============================================\n\tTWO SURVIVAL RULES\n============================================\n");
    typewriter("1. Never look behind you when footsteps approach.\n");
    typewriter("2. Turn on your flashlight when you see a ghost.\n");
    choice=choices("\n\nPress any number to continue (0 to exit): ");

    return choice;
}

void instructions() {
    //steps on how to play the game
    printf("\nGameplay mechanic:\n- The player can explore the Kitchen, Garage, and Bedroom in any order.\n- Each contains one riddle clue.\n- The Bathroom contains the fourth clue.\n- The four clues must be combined to solve the main riddle.\n- Solving the riddle unlocks the Basement.\n- The Secret Room can be discovered through a special clue or action.\n");
}
void story() {
    printHeader("THE INVITATION");
    typewriter("A mysterious magician has invited you to spend one night inside his haunted house.\nThe reward is one million pesos.You accept the challenge and enter the mansion.\n");
    lineEffect("As the door closes behind you, ",1000);
    typewriter("you hear a strange voice:\n\"Welcome. Let the game begin.\"");
    lineEffect("\nThe door locks.\nThere is no turning back...",3000);
    printHeader("YOUR NIGHTMARE BEGINS...");
}
int displayRooms() {
    int rooms;
    printHeader("AVAILABLE ROOMS");
    printf("\n[1] Kitchen\n[2] Garage\n[3] Bedroom\n[4] Bathroom (LOCKED)\n[5] Basement (LOCKED)\n[6] Secret Room (HIDDEN)\n[0] Return to the main menu");
    rooms=choices("\n\nRoom: ");

    return rooms;
}

int ghost() {

    int ghost=rand() %5;
    int choice=0;

    if(ghost==1) {
        lineEffect("\nA ghost clown appear! Boo!\n",100);

        do{
            printf("\n[1] Turn on the Flashlight\n[2] Ignore\n");
            choice=choices("Action:");
            if(choice==1){
                printf("\nYou turned on the flashlight.The ghost clown disappeared.\n\n");
            }else if(choice==2) {
                printf("\nYou broke the one of the rules!\n");
                p->lives--;
                displayStatus(p);
            }else {
            printf("\nInvalid Action!\n");
        }
        }while(choice != 1 && choice != 2);

    } else if(ghost==2) {

        lineEffect("\nA footsteps approaching...\n",100);
        do{
            printf("[1] Look behind\n[2] Ignore\n");
            choice=choices("Action:");
            if(choice==1){
                printf("\nYou broke the one of the rules!\n");
                p->lives--;
                displayStatus(p);
            }else if(choice==2) {
                printf("\nYou keep walking without looking back. The footsteps fade away.\n");
            }else {
            printf("\nInvalid Action!\n");
        }
        }while(choice != 1 && choice != 2);

    } else {
        printf("\nThe room is quiet...\n");
    }

    return choice;
}
void riddle() {

    printf("\nAnswer the riddle to unlock basement\n\"Four places hold the truth.\nFour answers hide the way.\nTake the first letter of each answer,\nAnd let their secrets show the way.\nI keep secrets behind my face.\nI stand between you and the unknown.\nWithout me, every door is open.\nWith me, the truth remains alone.\nWhat am I?\"\n");
    printf("Riddle Answer: ");


}


int choices(const char *input) {
    char Input[100];
    int value;
    char extra;

    while(1){
        printf("%s",input);
        if (fgets(Input, sizeof(Input), stdin) == NULL) {
            return 0;
        }

        if (sscanf(Input, "%d %c", &value, &extra)== 1) {
            return value;
        }else {
            printf("Invalid input!\n");
        }}
    }
void addClue(Player *p, const char *clueName) {

    if (strstr(p->cluesFound, clueName) != NULL) {
        printf("\nYou already collected the '%s' clue.\n", clueName);
        return;
    }

    if (p->cluesFound[0] != '\0') {
        strcat(p->cluesFound, ", ");
    }
    strcat(p->cluesFound, clueName);
    printf("\n[+] New Clue Collected: %s\n", clueName);

}
