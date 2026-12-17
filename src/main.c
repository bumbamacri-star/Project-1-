#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

#define SEED 42                   /* fixed seed for testing; use time(NULL) for random games */
#define LINE_LEN 64               /* max length of one input line */
#define SOS_SEQUENCE "...---..."  /* Morse SOS that unlocks Cheats */

#define MAX_HEALTH 10             /* max health of a castaway */
#define START_CASTAWAYS 4         /* castaways at the start of a normal game */
#define START_FOOD 8
#define START_WATER 8
#define MAX_CHEAT_CASTAWAYS 20    /* limit for the cheats menu */
#define MAX_CHEAT_RESOURCE 99     /* limit for the cheats menu */

#define MAP_SIZE 9                /* the map is MAP_SIZE x MAP_SIZE */
#define CAMP_POS 4                /* row and column of the camp */
#define MAX_DAYS 30               /* the game ends after this day */
#define MAX_STEPS 8               /* max steps of one expedition */

#define HIDDEN 0                  /* tile states */
#define REVEALED 1
#define VISITED 2

/* Terrain letters (lowercase = how a revealed tile is shown) */
#define T_CAMP '@'
#define T_BEACH 'b'
#define T_FOREST 'f'
#define T_SWAMP 'p'
#define T_HILL 'c'
#define T_SPRING 'o'
#define T_PATH '-'                /* shown as '=' once visited */
#define T_SHIPWRECK 'r'
#define T_CAVE 'g'
#define T_DEN 't'
#define T_LIGHTHOUSE 'l'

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

/* One castaway = one node of the team list */
typedef struct Castaway {
    int id;                    /* number in the name "Castaway N", never reused */
    int health;
    struct Castaway *next;     /* next castaway in order of arrival, NULL if last */
} Castaway;

/* One tile of the island map */
typedef struct {
    char terrain;              /* lowercase letter of the legend: 'b', 'f', 'p', ... */
    int state;                 /* HIDDEN, REVEALED or VISITED */
} Tile;

/* The whole state of a game */
typedef struct {
    int day;
    int food;
    int water;
    int wood;
    int rope;
    int hasOil;                /* key items: 1 = found */
    int hasLens;
    int hasKey;
    int hasNet;                /* unique Workshop tools: 1 = built */
    int hasCistern;
    int springFound;           /* 1 = a Spring was visited (gathering gives +2 Water) */
    Tile map[MAP_SIZE][MAP_SIZE];
    Castaway *team;            /* first castaway of the list, NULL if nobody is alive */
    int nextId;                /* number for the next new castaway */
    int code[4];               /* lighthouse padlock combination */
    int codeGenerated;         /* 1 = code[] already generated */
} Game;

/* ---------- Prototypes ---------- */

void readLine(char buffer[], int size);
int  readInt(const char prompt[], int min, int max);
int  readYesNo(const char prompt[]);
int  rollDie(void);
void setDefaultSettings(Settings *s);
void printMainMenu(int cheatsUnlocked);
int  updateSos(int matched, char symbol);
void runMainMenu(void);
void newGame(const Settings *s);
Castaway *addCastaway(Game *g, int health);
int  countCastaways(const Game *g);
void removeCastaway(Game *g, Castaway *dead);
Castaway *findCastaway(const Game *g, int id);
Castaway *chooseCastaway(const Game *g, int minHealth);
void freeTeam(Game *g);
void generateMap(Game *g);
int  isBorder(int r, int c);
int  isSpecial(char terrain);
void placeOnBorder(Game *g, char terrain);
void placeInside(Game *g, char terrain);
void forceSpring(Game *g);
char tileSymbol(const Tile *t, int showAll);
void printMap(const Game *g, int posRow, int posCol, int showAll);
void printStatus(const Game *g);
void campMenu(Game *g);
int  goOnExpedition(Game *g);
void printExpeditionHeader(const Game *g, int steps, const Castaway *explorer);
int  visitTile(Game *g, Castaway *explorer, int r, int c);
int  repeatsEvent(const Game *g, char terrain);
void hurt(Castaway *c, int amount);
void eventBeach(Game *g, Castaway *explorer);
void eventForest(Game *g, Castaway *explorer);
void eventSwamp(Game *g, Castaway *explorer);
void eventHill(Game *g, int r, int c);
void eventSpring(Game *g);
void eventPath(Game *g, int r, int c);
void eventShipwreck(Game *g, Castaway *explorer);
void eventCave(Game *g, Castaway *explorer);
void eventDen(Game *g, Castaway *explorer);
void eventLighthouse(Game *g, Castaway *explorer);
int  gatherResources(Game *g);
int  restTeam(Game *g);
void showStorehouse(const Game *g);
void workshop(Game *g);
void consume(int *resource, Castaway *c, const char name[]);
int  eveningPhase(Game *g);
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

/* Asks a Yes/No question until the answer is valid. Returns 1 for Yes, 0 for No */
int readYesNo(const char prompt[])
{
    char line[LINE_LEN];
    int i;

    while (1) {
        printf("%s", prompt);
        readLine(line, LINE_LEN);

        for (i = 0; line[i] != '\0'; i++) {
            line[i] = tolower(line[i]);
        }

        if (strcmp(line, "yes") == 0 || strcmp(line, "y") == 0) {
            return 1;
        }
        if (strcmp(line, "no") == 0 || strcmp(line, "n") == 0) {
            return 0;
        }
        printf("Please answer Yes or No.\n");
    }
}

/* ---------- Dice ---------- */

/* Rolls a 6-sided die: returns a number from 1 to 6 */
int rollDie(void)
{
    return rand() % 6 + 1;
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

/* ---------- New game ---------- */

/* Creates a new game from the settings, plays it, then frees the memory */
void newGame(const Settings *s)
{
    Game g;
    int i, r, c;

    g.day = 1;
    g.food = s->food;
    g.water = s->water;
    g.wood = s->wood;
    g.rope = s->rope;
    g.hasOil = 0;
    g.hasLens = 0;
    g.hasKey = 0;
    g.hasNet = 0;
    g.hasCistern = 0;
    g.springFound = 0;
    g.team = NULL;
    g.nextId = 1;
    g.codeGenerated = 0;

    for (i = 0; i < s->castaways; i++) {
        if (addCastaway(&g, s->health) == NULL) {
            printf("Not enough memory to start the game.\n");
            freeTeam(&g);
            return;
        }
    }

    generateMap(&g);

    if (s->revealMap) {
        for (r = 0; r < MAP_SIZE; r++) {
            for (c = 0; c < MAP_SIZE; c++) {
                if (g.map[r][c].state == HIDDEN) {
                    g.map[r][c].state = REVEALED;
                }
            }
        }
    }

    if (s->unlockFinal) {
        g.hasOil = 1;
        g.hasLens = 1;
        g.hasKey = 1;
        for (r = 0; r < MAP_SIZE; r++) {
            for (c = 0; c < MAP_SIZE; c++) {
                if (g.map[r][c].terrain == 'l' && g.map[r][c].state == HIDDEN) {
                    g.map[r][c].state = REVEALED;
                }
            }
        }
    }

    printf("\nA new adventure begins: %d castaways wash ashore on an unknown island.\n",
           countCastaways(&g));

    campMenu(&g);

    freeTeam(&g);
}

/* ---------- Team (linked list) ---------- */

/* Adds a new castaway at the end of the team. Returns it, or NULL if out of memory */
Castaway *addCastaway(Game *g, int health)
{
    Castaway *newC;
    Castaway *last;

    newC = malloc(sizeof(Castaway));
    if (newC == NULL) {
        return NULL;
    }
    newC->id = g->nextId;
    g->nextId++;
    newC->health = health;
    newC->next = NULL;

    if (g->team == NULL) {
        g->team = newC;
    } else {
        last = g->team;
        while (last->next != NULL) {
            last = last->next;
        }
        last->next = newC;
    }
    return newC;
}

/* Returns how many castaways are in the team */
int countCastaways(const Game *g)
{
    int count = 0;
    Castaway *cur = g->team;

    while (cur != NULL) {
        count++;
        cur = cur->next;
    }
    return count;
}

/* Removes a castaway from the team and frees its memory */
void removeCastaway(Game *g, Castaway *dead)
{
    Castaway *prev;

    if (g->team == dead) {
        g->team = dead->next;
    } else {
        prev = g->team;
        while (prev != NULL && prev->next != dead) {
            prev = prev->next;
        }
        if (prev == NULL) {
            return;   /* not in the team */
        }
        prev->next = dead->next;
    }
    free(dead);
}

/* Returns the castaway with this id, or NULL if there is none */
Castaway *findCastaway(const Game *g, int id)
{
    Castaway *cur;

    for (cur = g->team; cur != NULL; cur = cur->next) {
        if (cur->id == id) {
            return cur;
        }
    }
    return NULL;
}

/* Lets the player pick a castaway with at least minHealth health.
   Returns it, or NULL if nobody can be chosen or the player types 0 */
Castaway *chooseCastaway(const Game *g, int minHealth)
{
    Castaway *cur;
    Castaway *chosen;
    int canChoose = 0;
    int id;

    for (cur = g->team; cur != NULL; cur = cur->next) {
        if (cur->health >= minHealth) {
            canChoose++;
        }
    }
    if (canChoose == 0) {
        printf("No castaway has at least %d health.\n", minHealth);
        return NULL;
    }

    printf("\nChoose a castaway (at least %d health):\n", minHealth);
    for (cur = g->team; cur != NULL; cur = cur->next) {
        printf("  Castaway %d (%d health)%s\n", cur->id, cur->health,
               cur->health < minHealth ? "  - too weak" : "");
    }

    while (1) {
        id = readInt("Castaway number (0 to go back): ", 0, g->nextId - 1);
        if (id == 0) {
            return NULL;
        }
        chosen = findCastaway(g, id);
        if (chosen == NULL) {
            printf("There is no Castaway %d in the team.\n", id);
        } else if (chosen->health < minHealth) {
            printf("Castaway %d is too weak.\n", id);
        } else {
            return chosen;
        }
    }
}

/* Frees every castaway of the team */
void freeTeam(Game *g)
{
    Castaway *cur = g->team;
    Castaway *next;

    while (cur != NULL) {
        next = cur->next;
        free(cur);
        cur = next;
    }
    g->team = NULL;
}

/* ---------- Map ---------- */

/* Generates a new random island map (Section 4.4) */
void generateMap(Game *g)
{
    int r, c, roll;

    /* 1. beach on the border, random terrain inside, everything hidden */
    for (r = 0; r < MAP_SIZE; r++) {
        for (c = 0; c < MAP_SIZE; c++) {
            g->map[r][c].state = HIDDEN;

            if (isBorder(r, c)) {
                g->map[r][c].terrain = T_BEACH;
            } else {
                roll = rollDie();
                if (roll <= 2) {
                    g->map[r][c].terrain = T_FOREST;
                } else if (roll == 3) {
                    g->map[r][c].terrain = T_SWAMP;
                } else if (roll == 4) {
                    g->map[r][c].terrain = T_HILL;
                } else if (roll == 5) {
                    g->map[r][c].terrain = T_SPRING;
                } else {
                    g->map[r][c].terrain = T_PATH;
                }
            }
        }
    }

    /* 2. the camp in the center, already visited */
    g->map[CAMP_POS][CAMP_POS].terrain = T_CAMP;
    g->map[CAMP_POS][CAMP_POS].state = VISITED;

    /* 3. special locations, each one only once */
    placeOnBorder(g, T_SHIPWRECK);
    placeOnBorder(g, T_LIGHTHOUSE);
    placeInside(g, T_CAVE);
    placeInside(g, T_DEN);

    /* 4. at least one spring */
    forceSpring(g);
}

/* Returns 1 if (r, c) is on the edge of the map */
int isBorder(int r, int c)
{
    return r == 0 || c == 0 || r == MAP_SIZE - 1 || c == MAP_SIZE - 1;
}

/* Returns 1 for the camp and the special locations (tiles that must not be overwritten) */
int isSpecial(char terrain)
{
    return terrain == T_CAMP || terrain == T_SHIPWRECK || terrain == T_LIGHTHOUSE
        || terrain == T_CAVE || terrain == T_DEN;
}

/* Puts terrain on a random border tile that is still a plain beach */
void placeOnBorder(Game *g, char terrain)
{
    int r, c;

    do {
        r = rand() % MAP_SIZE;
        c = rand() % MAP_SIZE;
    } while (!isBorder(r, c) || g->map[r][c].terrain != T_BEACH);

    g->map[r][c].terrain = terrain;
}

/* Puts terrain on a random inner tile at least 3 steps from the camp */
void placeInside(Game *g, char terrain)
{
    int r, c, distance;

    do {
        r = rand() % (MAP_SIZE - 2) + 1;   /* from 1 to MAP_SIZE - 2 */
        c = rand() % (MAP_SIZE - 2) + 1;
        distance = abs(r - CAMP_POS) + abs(c - CAMP_POS);
    } while (distance < 3 || isSpecial(g->map[r][c].terrain));

    g->map[r][c].terrain = terrain;
}

/* If there is no spring, turns a random free inner tile into a spring */
void forceSpring(Game *g)
{
    int r, c;

    for (r = 1; r < MAP_SIZE - 1; r++) {
        for (c = 1; c < MAP_SIZE - 1; c++) {
            if (g->map[r][c].terrain == T_SPRING) {
                return;   /* there is already one */
            }
        }
    }

    do {
        r = rand() % (MAP_SIZE - 2) + 1;
        c = rand() % (MAP_SIZE - 2) + 1;
    } while (isSpecial(g->map[r][c].terrain));

    g->map[r][c].terrain = T_SPRING;
}

/* Returns the character that shows a tile on the map */
char tileSymbol(const Tile *t, int showAll)
{
    if (t->terrain == T_CAMP) {
        return T_CAMP;
    }
    if (t->state == HIDDEN && !showAll) {
        return '?';
    }
    if (t->state == VISITED) {
        if (t->terrain == T_PATH) {
            return '=';
        }
        return toupper(t->terrain);
    }
    return t->terrain;   /* revealed: lowercase */
}

/* Prints the map. (posRow, posCol) is where '#' is drawn: use -1, -1 for nobody.
   showAll = 1 shows hidden tiles too (for testing) */
void printMap(const Game *g, int posRow, int posCol, int showAll)
{
    int r, c;

    printf("  ");
    for (c = 0; c < MAP_SIZE; c++) {
        printf(" %d", c);
    }
    printf("\n");

    for (r = 0; r < MAP_SIZE; r++) {
        printf("%d ", r);
        for (c = 0; c < MAP_SIZE; c++) {
            if (r == posRow && c == posCol) {
                printf(" #");
            } else {
                printf(" %c", tileSymbol(&g->map[r][c], showAll));
            }
        }
        printf("\n");
    }

    printf("Legend: # castaway  @ Camp  b/B Beach  f/F Forest  p/P Swamp  c/C Hill\n");
    printf("        o/O Spring  -/= Path  r/R Shipwreck  g/G Cave  t/T Den  l/L Lighthouse  ? hidden\n");
}

/* ---------- Camp Menu (to do: Phase 3) ---------- */

/* Prints the status bar shown above the Camp Menu */
void printStatus(const Game *g)
{
    int found = 0;

    printf("Day %d of %d | Castaways alive: %d | Food %d | Water %d | Wood %d | Rope %d\n",
           g->day, MAX_DAYS, countCastaways(g), g->food, g->water, g->wood, g->rope);

    printf("Key items found:");
    if (g->hasOil) {
        printf(" Lamp Oil");
        found++;
    }
    if (g->hasLens) {
        printf("%s Lighthouse Lens", found > 0 ? "," : "");
        found++;
    }
    if (g->hasKey) {
        printf("%s Lighthouse Key", found > 0 ? "," : "");
        found++;
    }
    if (found == 0) {
        printf(" none");
    }
    printf("\n");
}

/* Main loop of the game: shows the Camp Menu until the game ends or the player quits */
void campMenu(Game *g)
{
    int choice;
    int dayUsed;

    while (1) {
        printf("\n");
        printStatus(g);
        printf("\nCamp Menu:\n");
        printf("1. Go on an expedition\n");
        printf("2. Gather nearby resources\n");
        printf("3. Rest\n");
        printf("4. Storehouse and Team\n");
        printf("5. Workshop\n");
        printf("6. Quit\n");
        choice = readInt("Select one of the menu options [1-6]: ", 1, 6);

        dayUsed = 0;

        switch (choice) {
            case 1:
                dayUsed = goOnExpedition(g);
                break;
            case 2:
                dayUsed = gatherResources(g);
                break;
            case 3:
                dayUsed = restTeam(g);
                break;
            case 4:
                showStorehouse(g);
                break;
            case 5:
                workshop(g);
                break;
            case 6:
                if (readYesNo("You are leaving the island: you will lose your progress. "
                              "Are you sure you want to proceed? [Yes/No]: ")) {
                    return;
                }
                break;
        }

        if (dayUsed && !eveningPhase(g)) {
            return;   /* game over */
        }
    }
}

/* ---------- Camp actions (stubs: to do) ---------- */

/* Day 11. Returns 1 if the day was used, 0 if the expedition did not start */
/* A castaway explores the island for up to MAX_STEPS steps (Section 4.5).
   Returns 1 if the day was used, 0 if nobody left */
int goOnExpedition(Game *g)
{
    Castaway *explorer;
    char line[LINE_LEN];
    char move;
    int row = CAMP_POS;
    int col = CAMP_POS;
    int newRow, newCol;
    int steps = 0;

    explorer = chooseCastaway(g, 3);
    if (explorer == NULL) {
        return 0;   /* nobody leaves: the day does not pass */
    }

    while (steps < MAX_STEPS) {
        printf("\n");
        printExpeditionHeader(g, steps, explorer);
        printMap(g, row, col, 0);

        printf("Choose a direction to march (w/a/s/d, r to return): ");
        readLine(line, LINE_LEN);

        if (strlen(line) != 1) {
            printf("Invalid move. Use w, a, s, d or r.\n");
            continue;
        }
        move = tolower(line[0]);

        if (move == 'r') {
            break;
        }

        newRow = row;
        newCol = col;
        switch (move) {
            case 'w':
                newRow--;
                break;
            case 's':
                newRow++;
                break;
            case 'a':
                newCol--;
                break;
            case 'd':
                newCol++;
                break;
            default:
                printf("Invalid move. Use w, a, s, d or r.\n");
                continue;
        }

        if (newRow < 0 || newRow >= MAP_SIZE || newCol < 0 || newCol >= MAP_SIZE) {
            printf("You cannot leave the island: the sea is all around.\n");
            continue;
        }

        row = newRow;
        col = newCol;
        steps++;

        if (!visitTile(g, explorer, row, col)) {
            /* the explorer died: explorer has been freed, do not use it anymore */
            printf("\nIsland map - Day %d | %d %s\n", g->day, steps, steps == 1 ? "step" : "steps");
            printMap(g, -1, -1, 0);
            printf("The expedition is over.\n");
            return 1;
        }
    }

    printf("\n");
    printExpeditionHeader(g, steps, explorer);
    printMap(g, -1, -1, 0);
    printf("You return to the camp.\n");
    return 1;
}

/* Prints "Island map - Day 1 | 3 steps | Castaway 1 (10 health)" */
void printExpeditionHeader(const Game *g, int steps, const Castaway *explorer)
{
    printf("Island map - Day %d | %d %s | Castaway %d (%d health)\n",
           g->day, steps, steps == 1 ? "step" : "steps", explorer->id, explorer->health);
}

/* What happens when the explorer enters tile (r, c).
   Returns 1 if the explorer is still alive, 0 if they died (and were removed from the team) */
int visitTile(Game *g, Castaway *explorer, int r, int c)
{
    Tile *tile = &g->map[r][c];
    char terrain = tile->terrain;

    if (terrain == T_CAMP) {
        printf("You pass by the camp.\n");
        return 1;
    }

    if (tile->state == VISITED && !repeatsEvent(g, terrain)) {
        printf("You have already explored this place. Nothing new here.\n");
        return 1;
    }

    tile->state = VISITED;

    switch (terrain) {
        case T_BEACH:
            eventBeach(g, explorer);
            break;
        case T_FOREST:
            eventForest(g, explorer);
            break;
        case T_SWAMP:
            eventSwamp(g, explorer);
            break;
        case T_HILL:
            eventHill(g, r, c);
            break;
        case T_SPRING:
            eventSpring(g);
            break;
        case T_PATH:
            eventPath(g, r, c);
            break;
        case T_SHIPWRECK:
            eventShipwreck(g, explorer);
            break;
        case T_CAVE:
            eventCave(g, explorer);
            break;
        case T_DEN:
            eventDen(g, explorer);
            break;
        case T_LIGHTHOUSE:
            eventLighthouse(g, explorer);
            break;
    }

    if (explorer->health == 0) {
        printf("Castaway %d did not survive the expedition.\n", explorer->id);
        removeCastaway(g, explorer);
        return 0;
    }
    return 1;
}

/* Returns 1 if a visited tile of this terrain still has an event:
   special locations not completed yet, and the lighthouse */
int repeatsEvent(const Game *g, char terrain)
{
    switch (terrain) {
        case T_SHIPWRECK:
            return !g->hasOil;
        case T_CAVE:
            return !g->hasLens;
        case T_DEN:
            return !g->hasKey;
        case T_LIGHTHOUSE:
            return 1;
        default:
            return 0;
    }
}

/* Takes health from a castaway, never below 0 */
void hurt(Castaway *c, int amount)
{
    c->health -= amount;
    if (c->health < 0) {
        c->health = 0;
    }
}

/* ---------- Terrain events (to do: Days 13-19) ---------- */

void eventBeach(Game *g, Castaway *explorer)
{
    (void)g;
    (void)explorer;
    printf("You walk on a Beach. (event: Day 15)\n");
}

void eventForest(Game *g, Castaway *explorer)
{
    (void)g;
    (void)explorer;
    printf("You enter a Forest. (event: Day 16)\n");
}

/* Swamp: on 1-2 leeches take 2 health, otherwise +1 Food */
void eventSwamp(Game *g, Castaway *explorer)
{
    int roll = rollDie();

    printf("You wade into a Swamp. A die is rolled: %d.\n", roll);
    if (roll <= 2) {
        hurt(explorer, 2);
        printf("Leeches! Castaway %d loses 2 health (%d left).\n", explorer->id, explorer->health);
    } else {
        g->food += 1;
        printf("You catch something to eat: +1 Food.\n");
    }
}

/* Hill: the 8 tiles around (r, c) are revealed */
void eventHill(Game *g, int r, int c)
{
    int dr, dc, nr, nc;

    printf("You climb a Hill. From the top you can see the land around you.\n");

    for (dr = -1; dr <= 1; dr++) {
        for (dc = -1; dc <= 1; dc++) {
            nr = r + dr;
            nc = c + dc;
            if (nr >= 0 && nr < MAP_SIZE && nc >= 0 && nc < MAP_SIZE
                && g->map[nr][nc].state == HIDDEN) {
                g->map[nr][nc].state = REVEALED;
            }
        }
    }
}

/* Spring: +4 Water, and from now on gathering gives +2 Water */
void eventSpring(Game *g)
{
    g->water += 4;
    printf("You find a Spring of fresh water: +4 Water.\n");
    if (!g->springFound) {
        g->springFound = 1;
        printf("From now on, gathering near the camp gives +2 Water.\n");
    }
}

void eventPath(Game *g, int r, int c)
{
    (void)g;
    (void)r;
    (void)c;
    printf("You visited a path. (event: Day 14)\n");
}

void eventShipwreck(Game *g, Castaway *explorer)
{
    (void)g;
    (void)explorer;
    printf("You reach the Shipwreck. (event: Day 17)\n");
}

void eventCave(Game *g, Castaway *explorer)
{
    (void)g;
    (void)explorer;
    printf("You enter the Coral Cave. (event: Day 18)\n");
}

void eventDen(Game *g, Castaway *explorer)
{
    (void)g;
    (void)explorer;
    printf("You approach the Jaguar's Den. (event: Day 17)\n");
}

void eventLighthouse(Game *g, Castaway *explorer)
{
    (void)g;
    (void)explorer;
    printf("You reach the Lighthouse. (event: Day 19)\n");
}

/* Each castaway with at least 3 health rolls a die (Table 1). Takes the whole day */
int gatherResources(Game *g)
{
    Castaway *cur;
    int roll;
    int gatherers = 0;

    printf("\nThe castaways look for resources near the camp.\n");

    for (cur = g->team; cur != NULL; cur = cur->next) {
        if (cur->health < 3) {
            printf("Castaway %d is too weak to gather (%d health).\n", cur->id, cur->health);
            continue;
        }
        gatherers++;
        roll = rollDie();
        printf("Castaway %d rolls %d: ", cur->id, roll);

        switch (roll) {
            case 1:
                cur->health -= 2;
                printf("gets hurt, -2 health (%d left).\n", cur->health);
                break;
            case 2:
                g->wood += 2;
                printf("+2 Wood.\n");
                break;
            case 3:
                g->food += 2;
                printf("+2 Food.\n");
                break;
            case 4:
                g->water += 2;
                printf("+2 Water.\n");
                break;
            case 5:
                g->food += 1;
                g->water += 1;
                printf("+1 Food, +1 Water.\n");
                break;
            case 6:
                g->food += 2;
                g->water += 2;
                printf("+2 Food, +2 Water.\n");
                break;
        }
    }

    if (gatherers > 0 && g->springFound) {
        g->water += 2;
        printf("The spring you discovered gives +2 Water.\n");
    }
    if (gatherers == 0) {
        printf("Nobody was strong enough to gather anything.\n");
    }
    return 1;
}

/* Every castaway recovers 3 health, up to MAX_HEALTH. Takes the whole day */
int restTeam(Game *g)
{
    Castaway *cur;

    printf("\nThe castaways rest at the camp.\n");

    for (cur = g->team; cur != NULL; cur = cur->next) {
        cur->health += 3;
        if (cur->health > MAX_HEALTH) {
            cur->health = MAX_HEALTH;
        }
        printf("Castaway %d now has %d health.\n", cur->id, cur->health);
    }
    return 1;
}

/* Day 10 */
/* Shows the health of every castaway, the resources, the items and the tools */
void showStorehouse(const Game *g)
{
    Castaway *cur;

    printf("\n=== Team ===\n");
    for (cur = g->team; cur != NULL; cur = cur->next) {
        printf("Castaway %d: %d/%d health\n", cur->id, cur->health, MAX_HEALTH);
    }

    printf("\n=== Storehouse ===\n");
    printf("Food: %d\n", g->food);
    printf("Water: %d\n", g->water);
    printf("Wood: %d\n", g->wood);
    printf("Rope: %d\n", g->rope);

    printf("\n=== Key items ===\n");
    printf("Lamp Oil: %s\n", g->hasOil ? "found" : "missing");
    printf("Lighthouse Lens: %s\n", g->hasLens ? "found" : "missing");
    printf("Lighthouse Key: %s\n", g->hasKey ? "found" : "missing");

    printf("\n=== Tools ===\n");
    printf("Fishing net: %s\n", g->hasNet ? "built" : "not built");
    printf("Cistern: %s\n", g->hasCistern ? "built" : "not built");
}

/* Day 21 */
void workshop(Game *g)
{
    (void)g;
    printf("The Workshop is not implemented yet.\n");
}

/* ---------- Evening phase ---------- */

/* Takes 1 from a resource; if it is 0, the castaway loses 2 health instead */
void consume(int *resource, Castaway *c, const char name[])
{
    if (*resource > 0) {
        (*resource)--;
    } else {
        c->health -= 2;
        if (c->health < 0) {
            c->health = 0;
        }
        printf("Castaway %d has no %s and loses 2 health (%d left).\n", c->id, name, c->health);
    }
}

/* End of the day. Returns 1 if the game goes on, 0 if it is game over */
int eveningPhase(Game *g)
{
    Castaway *cur;
    Castaway *next;

    printf("\n--- Evening of day %d ---\n", g->day);

    /* 1-2. everyone eats and drinks, in order of arrival */
    for (cur = g->team; cur != NULL; cur = cur->next) {
        consume(&g->food, cur, "Food");
        consume(&g->water, cur, "Water");
    }

    /* 3. castaways with 0 health die */
    cur = g->team;
    while (cur != NULL) {
        next = cur->next;
        if (cur->health == 0) {
            printf("Castaway %d did not survive the night.\n", cur->id);
            removeCastaway(g, cur);
        }
        cur = next;
    }

    /* 4. effects of the built tools */
    if (g->hasNet) {
        g->food++;
        printf("The fishing net brings +1 Food.\n");
    }
    if (g->hasCistern) {
        g->water++;
        printf("The cistern collects +1 Water.\n");
    }

    /* game over checks */
    if (g->team == NULL) {
        printf("\nGAME OVER: Nobody survived the island.\n\n");
        return 0;
    }
    if (g->day >= MAX_DAYS) {
        printf("\nGAME OVER: The hurricane season has arrived, nature has taken its course...\n\n");
        return 0;
    }

    /* 5. a new day begins */
    g->day++;
    return 1;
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
