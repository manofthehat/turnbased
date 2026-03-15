#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void attack(int attack, int *health) {
    *health -= attack;
}

void heal(int heal, int *health) {
    *health += heal;
}

int roll_chance(int i, int j, int k) {
    if (rand() % i + j > k) {
        return 1;
    }

    return 0;
}

int enemy_choice(int i, int j) {
    return rand() % i + j;
}

int main() {
    srand(time(NULL));
    
    printf("Welcome to turnbased!\n");
    printf("Type 1 to start playing.\n");

    int choice;

    scanf(" %d", &choice);
    
    if (choice == 1) {
        int player_hp = 100;
        int enemy_hp = 100;
        int player_atk = 5;
        int enemy_atk = 5;
        int player_heal = 2;
        int enemy_heal = 2;

        while (player_hp > 0 && enemy_hp > 0) {
            // Player Turn
            printf("Your current HP: %d. Enemy current HP: %d\n", player_hp, enemy_hp);
            printf("It's your turn. Please choose one of the following options:\n");
            printf("1. Attack\n2. Heal\n");

            scanf("%d", &choice);

            switch (choice) {
                case 1:
                    // Attack
                    // Roll a chance, if that chance succeeds, player attacks.
                    if (roll_chance(10, 1, 5)) {
                        printf("Attack success! It deals %d damage!\n", player_atk);
                        attack(player_atk, &enemy_hp);
                    } else {
                        printf("Attack failed.\n");
                    }
                    break;
                case 2:
                    // Heal
                    //Roll a chance, if that chance succeeds, player heals.
                    if (roll_chance(10, 1, 5)) {
                        printf("Heal success! You heal for %d HP!\n", player_heal);
                        heal(player_heal, &player_hp);
                    } else {
                        printf("Heal failed.\n");
                    }
                    break;
            }

            // Check if enemy HP is depleted.
            if (enemy_hp <= 0) {
                enemy_hp = 0;
                printf("Enemy defeated! You win!\n");
                break;
            }
            // Enemy turn
            printf("It's the enemy's turn.\n");
            printf("Your current HP: %d. Enemy current HP: %d\n", player_hp, enemy_hp);

            // Enemy decides its action.
            
            switch (enemy_choice(2, 1)) {
                case 1:
                    // Attack
                    // Roll a chance, if that chance succeeds, enemy attacks.
                    printf("Enemy decides to attack you.\n");
                    if (roll_chance(10, 1, 5)) {
                        printf("Attack success! It deals %d damage!\n", enemy_atk);
                        attack(enemy_atk, &player_hp);
                    } else {
                        printf("Attack failed.\n");
                    }
                    break;
                case 2:
                    // Heal
                    //Roll a chance, if that chance succeeds, enemy heals.
                    printf("Enemy decides to heal.\n");
                    if (roll_chance(10, 1, 5)) {
                        printf("Heal success! Enemy healed for %d HP!\n", enemy_heal);
                        heal(enemy_heal, &enemy_hp);
                    } else {
                        printf("Heal failed.\n");
                    }
                    break;
            }

            // Check if player HP is depleted.
            if (player_hp <= 0) {
                player_hp = 0;
                printf("You were defeated! Game over!\n");
                break;
            }
        }
        printf("Thanks for playing!");

        return 0;
    }
}