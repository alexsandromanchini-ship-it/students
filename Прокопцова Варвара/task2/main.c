#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#endif

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
#endif

    int mode;
    printf("Выберите режим игры:\n");
    printf("1 — Компьютер загадывает число, вы угадываете\n");
    printf("2 — Вы загадываете число, компьютер угадывает\n");
    printf("Ваш выбор (1 или 2): ");
    scanf("%d", &mode);

    if (mode == 1) {
        srand((unsigned int)time(NULL));
        int secret = rand() % 1000 + 1;
        int guess = 0;
        int attempts = 0;

        printf("\n Компьютер загадал число от 1 до 1000. Попробуйте угадать!\n");

        while (guess != secret) {
            printf("Введите вашу отгадку: ");
            scanf("%d", &guess);
            attempts++;

            if (guess < secret) {
                printf("Загаданное число больше\n");
            } else if (guess > secret) {
                printf("Загаданное число меньше\n");
            } else {
                printf("Угадали! Количество попыток: %d\n", attempts);
            }
        }

    } else if (mode == 2) {
        int user_secret;
        printf("\n Загадайте и введите число от 1 до 1000: ");
        scanf("%d", &user_secret);

        if (user_secret < 1 || user_secret > 1000) {
            printf("Ошибка: число должно быть в диапазоне от 1 до 1000!\n");
            return 1;
        }

        int low = 1;
        int high = 1000;
        int attempts = 0;
        char answer = ' ';

        printf("\n Отвечайте на попытки программы символами:\n");
        printf("  >  если ваше число БОЛЬШЕ предложенного\n");
        printf("  <  если ваше число МЕНЬШЕ предложенного\n");
        printf("  =  если программа УГАДАЛА\n\n");

        while (answer != '=') {
            if (low > high) {
                printf("Кажется, вы где-то ошиблись в подсказках! Диапазон исчерпан.\n");
                break;
            }

            int guess = low + (high - low) / 2;
            attempts++;

            printf("Попытка #%d. Это число %d? (>, <, =): ", attempts, guess);
            scanf(" %c", &answer);

            if (answer == '>') {
                low = guess + 1;
            } else if (answer == '<') {
                high = guess - 1;
            } else if (answer == '=') {
                printf("Программа угадала число %d! Количество попыток: %d\n", guess, attempts);
            } else {
                printf("Пожалуйста, введите только один из символов: >, < или =\n");
                attempts--;
            }
        }

    } else {
        printf("Ошибка: нужно выбрать 1 или 2.\n");
    }

    return 0;
}
