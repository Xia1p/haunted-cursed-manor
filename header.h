#ifndef HEADER_H
#define HEADER_H

typedef struct{
    char name[50],answer[20],cluesFound[50],ending[50];
    int lives;
    int bathroomKey;
    int visited[2][3];

}Player;

extern Player *p;


typedef enum {
    KITCHEN = 1,
    GARAGE,
    BEDROOM,
    BATHROOM,
    BASEMENT,
    SECRET_ROOM

}Room;
void showMap(Player *p);
int choices(const char *input);
void printHeader(const char *title);
int startGame();
void viewResults();
void saveResult();
int survivalRules();
int displayRooms();
int isgameOver(Player *p);
void instructions();
void story();
void displayStatus(Player *p);
void displayMenu();
int kitchen();
int bathroom();
int bedroom();
int basement();
int garage();
int secretRoom();
void riddle();
int ghost();
void addClue(Player *p, const char *clueName);
void typewriter(char text[]);
void lineEffect(char text[],int delay);
#endif // HEADER_H
