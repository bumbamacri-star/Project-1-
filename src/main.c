#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define SEED 42                   /* fixed seed for testing; use time(NULL) for random games */
#define LINE_LEN 64               /* max length of one input line */
#define SOS_SEQUENCE "...---..."  /* Morse SOS that unlocks Cheats */

#define MAX_HEALTH 10             /* max health of a castaway */
#define START_CASTAWAYS 4         /* castaways at the start of a normal game */
#define START_FOOD 8
#define START_WATER 8
#define MAX_CHEAT_CASTAWAYS 20    /* limit for the cheats menu */
#define MAX_CHEAT_RESOURCE 99     /* limit for the cheats menu */

/* ---------- Types ---------- */

/* Starting values of a new game (changed by the Cheats menu) */
typedef struct {
    int castaways;     /* number of initial castaways */
    int health;        /* starting health of each castaway */
    int food;
    int water;
    int wood;
    int rope;
    int revealMap;     /* 1 = all tiles revealed at the start */
    int unlockFinal;   /* 1 = key items owned and lighthouse revealed */
} Settings;

/* ---------- Prototypes ---------- */

void readLine(char buffer[], int size);
int  readInt(const char prompt[], int min, int max);
void setDefaultSettings(Settings *s);
void printMainMenu(int cheatsUnlocked);
int  updateSos(int matched, char symbol);
void runMainMenu(void);
void newGame(const Settings *s);
void showCredits(void);
void cheatsMenu(Settings *s);

/* ---------- main ---------- */

int main(void)
{
    srand(SEED);
    runMainMenu();
    printf("Goodbye!\n");
    return 0;
}

/* ---------- Input ---------- */

/* Reads a whole line from stdin, without the final '\n' */
void readLine(char buffer[], int size)
{
    int i = 0;
    int c;

    if (fgets(buffer, size, stdin) == NULL) {
        buffer[0] = '\0';
        return;
    }

    while (buffer[i] != '\n' && buffer[i] != '\0') {
        i++;
    }

    if (buffer[i] == '\n') {
        buffer[i] = '\0';
    } else {
        while ((c = getchar()) != '\n' && c != EOF) {
        }
    }
}

/* Asks for an integer between min and max, repeating until it is valid */
int readInt(const char prompt[], int min, int max)
{
    char line[LINE_LEN];
    int value;
    char extra;

    while (1) {
        printf("%s", prompt);
        readLine(line, LINE_LEN);

        if (sscanf(line, "%d %c", &value, &extra) == 1 && value >= min && value <= max) {
            return value;
        }
        printf("Invalid value. Enter a number between %d and %d.\n", min, max);
    }
}

/* ---------- Settings ---------- */

/* Puts the normal starting values of the game in s */
void setDefaultSettings(Settings *s)
{
    s->castaways = START_CASTAWAYS;
    s->health = MAX_HEALTH;
    s->food = START_FOOD;
    s->water = START_WATER;
    s->wood = 0;
    s->rope = 0;
    s->revealMap = 0;
    s->unlockFinal = 0;
}

/* ---------- Main Menu ---------- */

/* Prints 3 options, or 4 if cheats are unlocked */
void printMainMenu(int cheatsUnlocked)
{   
    printf("Main Menu:\n");
    printf("1. New Game\n");
    printf("2. Credits\n");
    if (cheatsUnlocked) {
        printf("3. Cheats\n");
        printf("4. Quit\n");
    } else {
        printf("3. Quit\n");
    }
}

/* Returns the new number of SOS symbols matched after typing 'symbol' */
int updateSos(int matched, char symbol)
{
    if (symbol == SOS_SEQUENCE[matched]) {
        matched++;
    } else {
        matched = (symbol == SOS_SEQUENCE[0]) ? 1 : 0;
    }
    return matched;
}

/* Main Menu loop: reads choices, detects SOS, calls the options */
void runMainMenu(void)
{
    char line[LINE_LEN];
    char choice;
    int cheatsUnlocked = 0;
    int sosMatched = 0;
    int running = 1;
    int showMenu = 1;
    Settings settings;

    setDefaultSettings(&settings);

    while (running) {   
        if (showMenu) {
            printMainMenu(cheatsUnlocked);
        }
        printf("Select one of the menu options [1-%d]: ", cheatsUnlocked ? 4 : 3);

        readLine(line, LINE_LEN);

        if (strlen(line) != 1) {
            printf("Invalid option. Please try again.\n");
            sosMatched = 0;
            showMenu = 1;
            continue;
        }

        choice = line[0];

        if (choice == '.' || choice == '-') {
            sosMatched = updateSos(sosMatched, choice);
            if (sosMatched == (int)strlen(SOS_SEQUENCE)) {
                printf("Cheats unlocked!\n");
                cheatsUnlocked = 1;
                sosMatched = 0;
                showMenu = 1;
            } else {
                showMenu = 0;
            }
            continue;
        }

        sosMatched = 0;
        showMenu = 1;

        switch (choice) {
            case '1':
                newGame(&settings);
                break;
            case '2':
                showCredits();
                break;
            case '3':
                if (cheatsUnlocked) {
                    cheatsMenu(&settings);
                } else {
                    running = 0;
                }
                break;
            case '4':
                if (cheatsUnlocked) {
                    running = 0;
                } else {
                    printf("Invalid option. Please try again.\n");
                }
                break;
            default:
                printf("Invalid option. Please try again.\n");
                break;
        }
    }
}

void newGame(const Settings *s)
{
    /* TODO */
}

void showCredits(void)
{
    printf("Credits:\n");
    printf("This game was developed by Andrea Macri'.\n");
}

void cheatsMenu(Settings *s)
{
    int choice;

    do {
        printf("\nCheats Menu:\n");
        printf("1. Number of castaways   (now %d)\n", s->castaways);
        printf("2. Castaways' health     (now %d)\n", s->health);
        printf("3. Food                  (now %d)\n", s->food);
        printf("4. Water                 (now %d)\n", s->water);
        printf("5. Wood                  (now %d)\n", s->wood);
        printf("6. Rope                  (now %d)\n", s->rope);
        printf("7. Reveal the whole map  (now %s)\n", s->revealMap ? "ON" : "OFF");
        printf("8. Unlock final mission  (now %s)\n", s->unlockFinal ? "ON" : "OFF");
        printf("9. Reset to default values\n");
        printf("0. Back to Main Menu\n");

        choice = readInt("Select one of the menu options [0-9]: ", 0, 9);

        switch (choice) {
            case 1:
                s->castaways = readInt("Number of castaways [1-20]: ", 1, MAX_CHEAT_CASTAWAYS);
                break;
            case 2:
                s->health = readInt("Health of each castaway [1-10]: ", 1, MAX_HEALTH);
                break;
            case 3:
                s->food = readInt("Food [0-99]: ", 0, MAX_CHEAT_RESOURCE);
                break;
            case 4:
                s->water = readInt("Water [0-99]: ", 0, MAX_CHEAT_RESOURCE);
                break;
            case 5:
                s->wood = readInt("Wood [0-99]: ", 0, MAX_CHEAT_RESOURCE);
                break;
            case 6:
                s->rope = readInt("Rope [0-99]: ", 0, MAX_CHEAT_RESOURCE);
                break;
            case 7:
                s->revealMap = !s->revealMap;
                break;
            case 8:
                s->unlockFinal = !s->unlockFinal;
                break;
            case 9:
                setDefaultSettings(s);
                printf("Default values restored.\n");
                break;
        }
    } while (choice != 0);

    printf("\n");
}
