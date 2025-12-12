#include "s21_decimal.h"

// Изменение знака числа value и сохранение результата в result
int s21_negate(s21_decimal value, s21_decimal *result) {
    other_result status = OTHER_OK;

    if (result != NULL) {
        init_decimal(result);
        s21_set_scale(result, s21_get_scale(value));

        // Инвертируем знак
        if (s21_get_bit(value, 127) == 0) {
            s21_set_bit(result, 127);
        } else {
            s21_remove_bit(result, 127);
        }

        // Копирование битов числа value в result
        for (size_t i = 0; i < 96; i++) {
            if (s21_get_bit(value, i) == 1) {
                s21_set_bit(result, i);
            } else {
                s21_remove_bit(result, i);
            }
        }
    } else {
        status = OTHER_ERROR;
    }

    return status;
}
