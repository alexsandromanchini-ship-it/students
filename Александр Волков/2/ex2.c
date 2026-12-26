#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(void)
{
    int mode;
    int attempts = 0;

    puts("1 - You guess the number");
    puts("2 - The computer guesses the number");
    printf("Choose a mode: ");

    if (scanf("%d", &mode) != 1 || (mode != 1 && mode != 2)) {
        puts("Invalid mode.");
        return 1;
    }

    if (mode == 1) {
        srand((unsigned int)time(NULL));
        int secret = rand() % 1000 + 1;
        int guess;

        while (1) {
            printf("Enter your guess (1 to 1000): ");

            if (scanf("%d", &guess) != 1) {
                puts("Enter an integer.");
                return 1;
            }

            if (guess < 1 || guess > 1000) {
                puts("The number must be from 1 to 1000.");
                continue;
            }

            attempts++;

            if (guess < secret) {
                puts("The secret number is higher.");
            } else if (guess > secret) {
                puts("The secret number is lower.");
            } else {
                puts("Correct!");
                break;
            }
        }
    } else {
        int left = 1;
        int right = 1000;

        puts("Think of a number from 1 to 1000. Do not enter it.");
        puts("> - Your number is higher");
        puts("< - Your number is lower");
        puts("= - The guess is correct");

        while (left <= right) {
            int guess = (left + right) / 2;
            char answer;
            attempts++;

            printf("My guess is %d. Enter >, < or =: ", guess);

            while (1) {
                if (scanf(" %c", &answer) != 1) {
                    return 1;
                }

                if (answer == '>' || answer == '<' || answer == '=') {
                    break;
                }

                printf("Invalid symbol. Enter >, < or =: ");
            }

            if (answer == '=') {
                printf("The computer guessed your number: %d!\n", guess);
                printf("Number of attempts: %d\n", attempts);
                return 0;
            } else if (answer == '>') {
                left = guess + 1;
            } else {
                right = guess - 1;
            }
        }

        puts("Your answers are inconsistent. No possible number remains.");
    }

    printf("Number of attempts: %d\n", attempts);
    return 0;
}
