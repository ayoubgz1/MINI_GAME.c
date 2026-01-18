#include <math.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// --- Struct Definitions ---

typedef struct player {
    int number;
    char name[20];
    int age;
} player;

typedef struct queueRecord {
    struct player player;
    struct queueRecord *next;
} queueRecord;

typedef struct queue {
    struct queueRecord *head, *tail;
} queue;

// --- Queue Operations ---

void initQueue(queue *q) {
    q->head = NULL;
    q->tail = NULL;
}

void Enqueue(queue *q, player player) {
    queueRecord *cell = malloc(sizeof(queueRecord));
    if (!cell)
        return;
    cell->player = player;
    cell->next = NULL;

    if (q->head == NULL) {
        q->head = q->tail = cell;
    } else {
        q->tail->next = cell;
        q->tail = cell;
    }
}

void Dequeue(queue *q, player *P) {
    if (q->head == NULL)
        return;

    queueRecord *tmp = q->head;
    *P = tmp->player;
    q->head = q->head->next;

    if (q->head == NULL) {
        q->tail = NULL;
    }

    free(tmp);
}

bool isEmptyQueue(queue *q) { return (q->head == NULL); }

// --- Stack Definitions ---

typedef struct stackRecord {
    int priority;
    queue q;
    struct stackRecord *next;
} stackRecord;

typedef stackRecord *stack;

// --- Stack Operations ---

void push(stack *s) {
    stackRecord *cell = malloc(sizeof(stackRecord));
    initQueue(&cell->q);

    if (*s == NULL) {
        cell->priority = 3;
        cell->next = NULL;
    } else {
        cell->priority = (*s)->priority - 1;
        cell->next = *s;
    }
    *s = cell;
}

void initStack(stack *s) {
    *s = NULL;
    for (int i = 0; i < 3; i++) {
        push(s);
    }
}

queue *getF1(stack s) {
    if (s && s->priority == 1)
        return &(s->q);
    return NULL;
}

queue *getF(stack s) {
    // Top is 1, Mid is 2, Bot is 3.
    stack temp = s;
    while (temp) {
        if (temp->priority == 2)
            return &(temp->q);
        temp = temp->next;
    }
    return NULL;
}

queue *getF3(stack s) {
    stack temp = s;
    while (temp) {
        if (temp->priority == 3)
            return &(temp->q);
        temp = temp->next;
    }
    return NULL;
}

// --- Display Helper (NEW) ---
void printQueueContent(queue *q) {
    if (!q || !q->head) {
        printf("[ Empty ]");
        return;
    }
    queueRecord *temp = q->head;
    printf("[ ");
    while (temp) {
        printf("%s | ", temp->player.name);
        temp = temp->next;
    }
    printf("]");
}

void printAllQueues(stack s, queue lp, queue lg) {
    printf("\n----- Queue Status -----\n");
    printf("F1 (High Priorite): "); printQueueContent(getF1(s)); printf("\n");
    printf("F  (Normal)   : "); printQueueContent(getF(s)); printf("\n");
    printf("F3 (Low Priorite) : "); printQueueContent(getF3(s)); printf("\n");
    printf("LP (Losers)   : "); printQueueContent(&lp); printf("\n");
    printf("LG (Legends)  : "); printQueueContent(&lg); printf("\n");
    printf("------------------------\n");
}

// --- Game Logic Helpers ---

int sumDigit(int number) {
    int sum = 0;
    while (number > 0) {
        sum = sum + number % 10;
        number = number / 10;
    }
    return sum;
}

bool isMultipleOfFive(int sum) { return (sum % 5 == 0); }

int GenerateRandomIntegerValue() { return rand() % 1000; }

int GCD(int a, int b) {
    if (a == 0) {
        return b;
    } else {
        return GCD(b % a, a);
    }
}

bool selectPlayer(stack s, player *p) {
    stack tempS = s;
    while (tempS != NULL) {
        if (!isEmptyQueue(&(tempS->q))) {
            Dequeue(&(tempS->q), p);
            return true;
        }
        tempS = tempS->next;
    }
    return false;
}

typedef struct playerStates {
    int numberOfwins;
    int winStreak;
    int numberOfLoses;
    int loseStreak;
    bool eliminated;
} playerStates;

int isDigitOfNumber(int a, int b, int gcd) {
    while (gcd != 0) {
        int tmpA = a;
        int tmpB = b;
        int tmpgcd = gcd % 10;

        while (tmpA != 0) {
            if (tmpA % 10 == tmpgcd)
                return 1;
            tmpA /= 10;
        }

        while (tmpB != 0) {
            if (tmpB % 10 == tmpgcd)
                return 1;
            tmpB /= 10;
        }
        gcd /= 10;
    }
    return 0;
}

void GameRound(stack s, queue *lp, queue *lg, player *winner, int roundnumb, playerStates *stats, int n) {
    int mood;
    if (roundnumb < 3 * n) {
        mood = 1;
    } else {
        mood = 2;
    }

    int score1 = 0;
    int score2 = 0;
    int turn = 0;
    player p1, p2;
    bool found1, found2;


    if (winner->number == -1) {
        found1 = selectPlayer(s, &p1);
        found2 = selectPlayer(s, &p2);
    } else {
        p1 = *winner;
        found2 = selectPlayer(s, &p2);
        found1 = true;
    }

    if (!found1 || !found2) {
        if (found1 && !found2) {
           Enqueue(getF(s), p1);
           winner->number = -1;
        }
        printf("Not enough players to play a round. STOPPING.\n");
        winner->number = -99;
        return;
    }

    printf("\n--- Round %d ---\n", roundnumb);
    printf("Match: %s VS %s \n", p1.name, p2.name);

    if (mood == 1) { // strategy 1
        printf("Strategy: Sum Digits multiple of 5\n");
        while (abs(score1 - score2) < 3 && turn < 12) {
            turn++;
            int sum1 = sumDigit(GenerateRandomIntegerValue());
            int sum2 = sumDigit(GenerateRandomIntegerValue());

            if (isMultipleOfFive(sum1)) score1++;
            if (isMultipleOfFive(sum2)) score2++;
        }
    } // fin strategy 1

    if (mood == 2) { // strategy 2
        printf("Strategy: GCD Digits\n");
        while (abs(score1 - score2) < 3 && turn < 16) {
            turn++;
            int a = GenerateRandomIntegerValue();
            int b = GenerateRandomIntegerValue();
            score1 += isDigitOfNumber(a, b, GCD(a, b));

            a = GenerateRandomIntegerValue();
            b = GenerateRandomIntegerValue();
            score2 += isDigitOfNumber(a, b, GCD(a, b));
        }
    }

    printf("Final Score: %s (%d) - %s (%d)\n", p1.name, score1, p2.name, score2);

    queue *destQ;

    if (score1 == score2) {
        printf("Result: Draw! Both return to Queue F.\n");
        winner->number = -1;
        destQ = getF(s);
        Enqueue(destQ, p1);
        Enqueue(destQ, p2);
        printAllQueues(s, *lp, *lg); // Show queues even on draw
        return;
    }

    player *roundWinner, *roundLoser;

    if (score1 > score2) {
        roundWinner = &p1;
        roundLoser = &p2;
    } else {
        roundWinner = &p2;
        roundLoser = &p1;
    }

    printf("Winner: %s\n", roundWinner->name);
    *winner = *roundWinner;


    int winID = roundWinner->number - 1;
    int loseID = roundLoser->number - 1;


    stats[winID].numberOfwins++;
    stats[winID].winStreak++;
    stats[winID].loseStreak = 0;

    bool winnerRetired = false;

    // --- WINNER LOGIC MODIFIED HERE ---
    if (stats[winID].numberOfwins >= 5 || (stats[winID].winStreak >= 2 && mood == 2)) {
        stats[winID].eliminated = false;
        Enqueue(lg, *roundWinner);
        printf(">>> Player %s promoted to LEGENDS (LG)!\n", roundWinner->name);
        winner->number = -1;
        winnerRetired = true;
    }
    // MODIFICATION: In Strategy 2, Winner goes to F1 and stops playing (reset winner)
    else if (mood == 2) {
        printf("Strategy 2 Rule: Winner %s moves to F1 Queue.\n", roundWinner->name);
        destQ = getF1(s);
        Enqueue(destQ, *roundWinner);
        winner->number = -1; // Reset so they don't stay as King of Hill
        winnerRetired = true;
    }
    // Strategy 1 Logic (Original): Moves to F1 on streak 3, otherwise stays
    else if (stats[winID].winStreak >= 3 && mood == 1) {
        printf("%s reached 3 win streak! Moving to Priority Queue (F1) and resetting Hill.\n", roundWinner->name);
        destQ = getF1(s);
        Enqueue(destQ, *roundWinner);
        winner->number = -1;
        winnerRetired = true;
    }
    // Implicit Else: For Strategy 1, if not streak 3, winner stays (winner->number remains valid)



    stats[loseID].numberOfLoses++;
    stats[loseID].loseStreak++;
    stats[loseID].winStreak = 0;

    if (stats[loseID].numberOfLoses >= 5 || (stats[loseID].numberOfLoses >= 2 && mood == 2)) {
        stats[loseID].eliminated = true;
        printf(">>> PLAYER %s IS ELIMINATED! Sent to LP.\n", roundLoser->name);
        Enqueue(lp, *roundLoser);
    } else {
        if (stats[loseID].loseStreak >= 3 && mood == 1) {
            destQ = getF3(s);
            printf("Player %s sent to Low Priority (F3).\n", roundLoser->name);
        } else {
            destQ = getF(s);
            printf("Player %s return to Queue (F).\n", roundLoser->name);
        }
        Enqueue(destQ, *roundLoser);
    }

    // --- PRINT QUEUES AT END OF ROUND ---
    printAllQueues(s, *lp, *lg);
}

void addPlayer(const char *name, int age, queue *initialQ, int i,
               player *players, playerStates *states) {
    strncpy(players[i].name, name, 19);
    players[i].name[19] = '\0';
    players[i].age = age;
    players[i].number = i + 1;

    states[i].numberOfwins = 0;
    states[i].winStreak = 0;
    states[i].numberOfLoses = 0;
    states[i].loseStreak = 0;
    states[i].eliminated = false;
    Enqueue(initialQ, players[i]);
}

int main() {
    srand(time(NULL));

    playerStates *states = malloc(sizeof(playerStates) * 6);
    player *players = malloc(sizeof(player) * 6);

    stack s;
    queue lp;
    queue lg;
    initQueue(&lp);
    initQueue(&lg);

    initStack(&s);
    queue *initialQ = getF(s);

    addPlayer("Haroun", 20, initialQ, 0, players, states);
    addPlayer("Ayoub", 19, initialQ, 1, players, states);
    addPlayer("Raaouf", 23, initialQ, 2, players, states);
    addPlayer("Mohamed", 15, initialQ, 3, players, states);
    addPlayer("Amir", 62, initialQ, 4, players, states);
    addPlayer("Samir", 45, initialQ, 5, players, states);

    printf("--- Players Initialized ---\n");
    for (int i = 0; i < 6; i++) {
        printf("Player %d: %s, Age: %d\n", i + 1, players[i].name, players[i].age);
    }

    player currentWinner;
    currentWinner.number = -1; // -1 means no one is currently King of the Hill

    int round = 1;
    int playersLeft = 6;
    int n = 6;

    while (playersLeft > 1 && round < 100) {

        GameRound(s, &lp, &lg, &currentWinner, round, states, n);

        if (currentWinner.number == -99) break;

        playersLeft = 0;
        for (int i = 0; i < 6; i++) {
            if (!states[i].eliminated)
                playersLeft++;
        }
        round++;
    }

    printf("\n\n################ GAME OVER ################\n");

    printf("Remaining Players / Winners:\n");
    for (int i = 0; i < 6; i++) {
        if (!states[i].eliminated) {
            printf("- %s (Wins: %d)\n", players[i].name, states[i].numberOfwins);
        }
    }


    free(states);
    free(players);
    return 0;
}

