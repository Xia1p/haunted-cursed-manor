#include <stdio.h>
#include <string.h>
#include "header.h"

int kitchen() {
    int inspect;
    p->visited[0][0]=1;
    if(isgameOver(p)){
        return 1;
    }
    printf("\n[1] Rice Cooker\n[2] Ladle\n[0] Go back");
    inspect=choices("\nInspect: ");

     switch (inspect) {
        case 1: printf("You found a worm!\n");
            break;
        case 2: addClue(p,"Ladle");
            break;
        case 0: break;
        default: printf("Invalid choice");
     }
    if(isgameOver(p)){
        return 1;
    }
    return inspect;
}
int bathroom() {
    int inspect;
    p->visited[1][0]=1;
    if(isgameOver(p)){
        return 0;
    }
    printf("\n[1] Coin\n[2] Bathtub\n[3] Mirror\n[0] Go back");
    inspect=choices("\nInspect: ");

     switch (inspect) {
        case 1:addClue(p,"Coin");
            break;
        case 2:printf("You see a blood!\n");
            break;
        case 3:printf("You found a secret room!\n");
            secretRoom();
            break;
        case 0: break;
        default: printf("Invalid choice");
    }

    return inspect;

}
int bedroom() {
    int inspect;
    p->visited[0][2]=1;

    if (isgameOver(p)) {
        return 0;
    }
    printf("\n[1] Cabinet\n[2] Fan\n[3] Clock\n[0] Go back\n");
    inspect=choices("Inspect: ");

     switch (inspect) {
         case 1:printf("You found a key!\n");
            addClue(p,"Key");
            p->bathroomKey=1;
            displayStatus(p);
            break;
        case 2:printf("Nothing Found.\n");
            break;
        case 3:printf("Nothing Found.\n");
            break;
        case 0: break;
        default: printf("Invalid choice");
    }
    if(isgameOver(p)){
        return 1;
    }
    return inspect;


}
int basement() {
    int choice;
    int correctBox = 3;
    p->visited[1][1]=1;

    printf("                                        \n");
    typewriter("   YOU ENTER THE BASEMENT...\n");
    printf("\n\n");
    printf("You solved the main riddle and the door opens.\n");
    printf("In front of you are THREE mysterious boxes.\n\n");
    printf("A voice whispers: 'Only ONE statement is TRUE.'\n");
    printf("Find the box with the ESCAPE KEY.\n\n");

    char *boxes[] = {
    "The key is in Box 2.",
    "The key is NOT in here.",
    "The key is NOT in here."
};

printf("\n====== THE MYSTERY BOXES ======\n");

for(int i = 0; i < 3; i++) {
    printf("\n[ BOX %d ]\n%s\n", i + 1, boxes[i]);
}

printf("\n===============================\n");

    printf("Your attempt will cost 1 life. Choose wisely!\n\n");

    while (p->lives > 0) {
        printf("Which box will you open? (1, 2, or 3): ");
        choice=choices("\nChoice: ");

        if (choice == correctBox) {
            printf("\n*CLICK!* The box opens...\n");
            printf("YOU FOUND THE ESCAPE KEY!\n\n");

            printf("\nYou escape the basement! YOU WIN!\n");
            strcpy(p->ending, "VICTORY");
            return choice;
        } else if (choice >= 1 && choice <= 3) {
            p->lives--;
            if (p->lives > 0) {
                printf("\nWRONG! The box is empty and a trap activates!\n");
                printf("The basement shakes... lights flicker...\n");
                printf("You have %d lives(s) left. Think again!\n\n", p->lives);
            } else {
                printf("\nWRONG AGAIN!\n");
                printf("All boxes lock with a loud BANG!\n");

            }
        } else {
            printf("\nInvalid choice! Please pick 1, 2, or 3.\n\n");
        }
    }
    return 0;
}
int garage() {
    int inspect;
    p->visited[0][1]=1;

    if(isgameOver(p)){
        return 1;
    }
    printf("\n[1] Car\n[2] Oil\n[0] Exit ");
    inspect=choices("\nInspect: ");

     switch (inspect) {
         case 1:printf("You found a dead body!\n");
            break;
        case 2:addClue(p,"Oil");
            displayStatus(p);
            break;
        case 0: break;
        default: printf("Invalid choice");
    }

    return inspect;
}
int secretRoom() {
    int choice,confirm;
    p->visited[1][2]=1;
    typewriter("\n\tYOU DISCOVERED A SECRET ROOM...\n");
    do{
        printf("\n[1] Journal\n[2] Wall\n[3] Door\n[0] Go back\n");
        choice=choices("\nChoice: ");
    switch (choice) {
            case 1:
                typewriter("\n--- THE MAGICIAN'S JOURNAL ---\n");
                typewriter("\"The prize was never meant to be claimed.\n");
                typewriter("Every door inside this house feeds on hesitation.\n");
                typewriter("Leave through the hidden door and live\n");
                typewriter("but whatever watches here leaves with you.\"\n");
                break;
            case 2:
                printf("Faint tally marks cover the wall. None of them reach a full week.\n");
                break;
            case 3:
                int confirm = choices("\nThe door leads out with no reward, and you will be cursed. Escape anyway? [1] Yes [0] No: ");
                if (confirm == 1){
                    typewriter("\nYou unbolt the narrow door and slip out into the dark.\n");
                    typewriter("No prize. No morning light. Just footsteps matching yours.\n\n\t\tYOU ESCAPE!\n");
                    strcpy(p->ending, "CURSED_ESCAPE");
                return 0;
                }
                printf("\nYou step back from the narrow door.\n");
                break;
            case 0:
                printf("You step back toward the bathroom.\n");
                break;
            default:
                printf("Invalid choice! Pick 0 to 3.\n");
                break;
        }
    }while(choice!=0);
    return 0;
    }
