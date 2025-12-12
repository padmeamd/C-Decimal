#include "s21_decimal.h"

int s21_sub(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
    arith_result status = OK;

    if (result && !buffer_overflow(value_1, value_2, MIN)) {
        init_decimal(result);

        int sign_1 = s21_get_bit(value_1, 127);
        int sign_2 = s21_get_bit(value_2, 127);

        if (sign_1 == 0 && sign_2 == 0) {  // Оба числа положительные
            s21_sub_positive(value_1, value_2, result);
        } else if (sign_1 == 1 && sign_2 == 1) {  // Оба числа отрицательные
            s21_remove_bit(&value_1, 127);
            s21_remove_bit(&value_2, 127);
            s21_sub_positive(value_1, value_2, result);
            s21_set_bit(result, 127);
        } else {  // Числа с разными знаками
            if (sign_1) {
                s21_add_positive(value_1, value_2, result);
                s21_set_bit(result, 127);
            } else {
                s21_add_positive(value_1, value_2, result);
            }
        }
    } else {
        status = buffer_overflow(value_1, value_2, MIN);
        if (result) init_decimal(result);
    }

    return status;
}