#include <stdint.h>

// Состояния конечного автомата (сумма в автомате от 0 до 7 руб.)
typedef enum {
    S0 = 0, S1, S2, S3, S4, S5, S6, S7
} State;

// Входные сигналы (номиналы монет)
typedef enum {
    I1 = 1,
    I2 = 2,
    I5 = 5,
    I10 = 10
} Input;

// Выходные сигналы автомата
typedef struct {
    int Pour_water; // Налить воды
    int Change1;    // Сдача 1 руб.
    int Change2;    // Сдача 2 руб.
    int Change22;   // Сдача 2 по 2 руб.
    int Change5;    // Сдача 5 руб.
} Output;

// Функция перехода состояний и формирования выходов (Вариант 12, X = 8 руб.)
State fsm_step(State current_state, Input insert, Output *out) {
    out->Pour_water = 0;
    out->Change1 = 0;
    out->Change2 = 0;
    out->Change22 = 0;
    out->Change5 = 0;

    State next_state = current_state;

    switch (current_state) {
        case S0:
            if (insert == I1) next_state = S1;
            else if (insert == I2) next_state = S2;
            else if (insert == I5) next_state = S5;
            else if (insert == I10) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change2 = 1; // Сдача 2 руб.
            }
            break;

        case S1:
            if (insert == I1) next_state = S2;
            else if (insert == I2) next_state = S3;
            else if (insert == I5) next_state = S6;
            else if (insert == I10) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change1 = 1;
                out->Change2 = 1; // Сдача 3 руб. (1 + 2)
            }
            break;

        case S2:
            if (insert == I1) next_state = S3;
            else if (insert == I2) next_state = S4;
            else if (insert == I5) next_state = S7;
            else if (insert == I10) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change22 = 1; // Сдача 4 руб. (2 по 2)
            }
            break;

        case S3:
            if (insert == I1) next_state = S4;
            else if (insert == I2) next_state = S5;
            else if (insert == I5) {
                next_state = S0;
                out->Pour_water = 1; // Без сдачи (3 + 5 = 8)
            } else if (insert == I10) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change5 = 1; // Сдача 5 руб.
            }
            break;

        case S4:
            if (insert == I1) next_state = S5;
            else if (insert == I2) next_state = S6;
            else if (insert == I5) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change1 = 1; // Сдача 1 руб.
            } else if (insert == I10) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change5 = 1;
                out->Change1 = 1; // Сдача 6 руб. (5 + 1)
            }
            break;

        case S5:
            if (insert == I1) next_state = S6;
            else if (insert == I2) next_state = S7;
            else if (insert == I5) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change2 = 1; // Сдача 2 руб.
            } else if (insert == I10) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change5 = 1;
                out->Change2 = 1; // Сдача 7 руб. (5 + 2)
            }
            break;

        case S6:
            if (insert == I1) next_state = S7;
            else if (insert == I2) {
                next_state = S0;
                out->Pour_water = 1; // Без сдачи (6 + 2 = 8)
            } else if (insert == I5) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change2 = 1;
                out->Change1 = 1; // Сдача 3 руб. (2 + 1)
            } else if (insert == I10) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change5 = 1;
                out->Change2 = 1;
                out->Change1 = 1; // Сдача 8 руб. (5 + 2 + 1)
            }
            break;

        case S7:
            if (insert == I1) {
                next_state = S0;
                out->Pour_water = 1; // Без сдачи (7 + 1 = 8)
            } else if (insert == I2) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change1 = 1; // Сдача 1 руб.
            } else if (insert == I5) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change22 = 1; // Сдача 4 руб. (2 по 2)
            } else if (insert == I10) {
                next_state = S0;
                out->Pour_water = 1;
                out->Change5 = 1;
                out->Change22 = 1; // Сдача 9 руб. (5 + 2 по 2)
            }
            break;
    }

    return next_state;
}

// Глобальные переменные для удобного просмотра в окне Watch в Keil
volatile State prev_state = S0;
volatile State current_state = S0;
volatile int current_coin = 0;
volatile int total_change = 0;
Output out;

int main(void) {
    // Тестовый набор монет:
    // 1) 5 + 2 + 1 = 8 руб. (выдача без сдачи)
    // 2) 10 руб. (выдача, сдача 2 руб.)
    // 3) 2 + 5 + 10 = 17 руб. (выдача, сдача 9 руб.: Change5=1, Change22=1)
    int test_coins[] = {5, 2, 1, 10, 2, 5, 10};
    int num_steps = sizeof(test_coins) / sizeof(test_coins[0]);

    for (int i = 0; i < num_steps; i++) {
        current_coin = test_coins[i];
        prev_state = current_state;
        
        // Шаг конечного автомата
        current_state = fsm_step(current_state, (Input)current_coin, &out);
        
        // Подсчет итоговой сдачи для проверки
        total_change = out.Change1 * 1 + out.Change2 * 2 + out.Change22 * 4 + out.Change5 * 5;

        // >>> ПОСТАВЬТЕ ТОЧКУ ОСТАНОВА (BREAKPOINT) НА СЛЕДУЮЩЕЙ СТРОКЕ <<<
        __asm("NOP"); 
    }

    while (1) {
        // Конец тестирования
    }
}
