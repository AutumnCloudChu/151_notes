#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define CHOICE_NUM 5
#define ADDITION 3

typedef struct{
    int suspect;
    int location;
    int weapon;
} cases;

void random_select(cases *guess){
    int sus = rand()%CHOICE_NUM;
    int loc = rand()%CHOICE_NUM;
    int wpn = rand()%CHOICE_NUM;
    *guess = (cases){sus, loc, wpn};
}

void printf_selections(int round){
    printf("* Round%d\n", round);
    printf("  Suspects: 1. Butcher 2. Hairdresser 3. Salesman 4. Banker 5. Student\n");
    printf("  Locations: 1. Lounge 2. Lobby 3. Reception 4. Restaurant 5. Coffee shop\n");
    printf("  Weapons: 1. Hammer 2. Fork 3. Knife 4. Poison 5. Candlestick\n");
    printf("  Select a suspect, a location, and a weapon: ");
}

void interprete(cases guess){
    const char sus[5][16] = { "butcher", "hairdresser", "salesman", "banker", "student"};
    const char loc[5][16] = { "lounge", "lobby", "reception", "restaurant", "coffee shop"};
    const char wpn[5][16] = {"hammer", "scissors", "knife", "poison", "candlestick"};
    printf("You suspect the %s to have killed Janis in the %s using a %s\n", sus[guess.suspect], loc[guess.location], wpn[guess.weapon]);
}

int single_round(cases ans, cases *to_be_recorded){
    int ch, sus, loc, wpn = 0;
    while ((scanf("%d %d %d", &sus, &loc, &wpn) != 3) || (sus > 5) || (sus < 1)|| (loc > 5) || (loc < 1)|| (wpn > 5) || (wpn < 1)){
        printf("  wrong input format!\n");
        while (((ch = getchar()) != EOF) && (ch != '\n'));
        printf("  input again: ");
    }
    cases guess = (cases) {sus - 1, loc - 1, wpn - 1};
    interprete(guess);
    int cnt = 0;
    if (ans.location == guess.location){
        cnt++;
    }
    if (ans.weapon == guess.weapon){
        cnt++;
    }
    if (ans.suspect == guess.suspect){
        cnt++;
    }
    printf("You made %d correct guess(es)\n", cnt);
    *to_be_recorded = guess;
    if (cnt == 3){
        return 1;
    }
    return 0;
}

int main(void){
    srand((unsigned int)time(NULL));
    cases answer;
    random_select(&answer);
    cases *guesses = calloc((size_t)ADDITION, sizeof(cases));
    if (guesses == NULL){
        exit(EXIT_FAILURE);
    }
    int len = 0;
    int capacity = ADDITION;
    printf("Lady Janis has been killed at the Carlton Mansion. Will you discover the murderer?\n");
    int round = 1;
    int end_or_not = 0;
    for (round = 1; round <= 10; round++){
        printf_selections(round);
        end_or_not = single_round(answer, &guesses[round-1]);
        len++;
        if (len == capacity){
            capacity += ADDITION;
            guesses = realloc(guesses, (size_t)capacity * sizeof(cases));
            if (guesses == NULL){
                exit(EXIT_FAILURE);
            }
        }
        if (end_or_not == 1){
            printf("Congratulations, you solved the case using the following sequence:\n");
            for (int i = 0; i < len; i++){
                printf("  %d. ", i + 1);
                interprete(guesses[i]);
            }
            printf("Conclusion: ");
            interprete(guesses[len - 1]);
            break;
        }
    }
    if (end_or_not == 0){
        printf("Game over, you failed to solve the case using the following sequence:\n");
        for (int i = 0; i < len; i++){
            printf("  %d. ", i + 1);
            interprete(guesses[i]);
        }
    }
    free(guesses);
    return 0;
}
