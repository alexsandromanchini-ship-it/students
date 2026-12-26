#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

int main(void)
{
    int n;
    char secret[6];
    char guess[64];
    int used[10] = {0};

    printf("Enter the number of digits (2 to 5): ");
    if (scanf("%d", &n) != 1 || n < 2 || n > 5) {
        printf("Enter an integer from 2 to 5.\n");
        return 1;
    }

    srand((unsigned int)time(NULL));

    for (int i = 0; i < n; i++) {
        int digit;

        do {
            digit = rand() % 10;
        } while (used[digit] || (i == 0 && digit == 0));

        secret[i] = '0' + digit;
        used[digit] = 1;
    }
    secret[n] = '\0';

    while (1) {
        printf("Enter your guess (%d different digits): ", n);
        if (scanf("%63s", guess) != 1) {
            return 0;
        }

        if (strlen(guess) != (size_t)n || guess[0] == '0') {
            printf("Wrong length or leading zero. Try again.\n");
            continue;
        }
        int seen[10] = {0};
        int valid = 1;

        for (int i = 0; i < n; i++) {
            if (guess[i] < '0' || guess[i] > '9') {
                valid = 0;
                break;
            }

            int digit = guess[i] - '0';
            if (seen[digit]) {
                valid = 0;
                break;
            }
            seen[digit] = 1;
        }

        if (!valid) {
            printf("Use digits without repeats. Try again.\n");
            continue;
        }

        int bulls = 0;
        int cows = 0;

        for (int i = 0; i < n; i++) {
            if (guess[i] == secret[i]) {
                bulls++;
            } else {
                for (int j = 0; j < n; j++) {
                    if (guess[i] == secret[j]) {
                        cows++;
                        break;
                    }
                }
            }
        }

        printf("Bulls: %d, Cows: %d\n", bulls, cows);

        if (bulls == n) {
            printf("You guessed the number: %s!\n", secret);
            break;
        }
    }

    return 0;
}
