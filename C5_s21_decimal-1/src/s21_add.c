#include "s21_decimal.h"

int s21_add(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
    arith_result status = OK;

    if (result && !buffer_overflow(value_1, value_2, PLUS)) {
        init_decimal(result);

        int sign_1 = s21_get_bit(value_1, 127);
        int sign_2 = s21_get_bit(value_2, 127);

        if (sign_1 == 0 && sign_2 == 0) {  // Оба числа положительные
            s21_add_positive(value_1, value_2, result);
        } else if (sign_1 == 1 && sign_2 == 1) {  // Оба числа отрицательные
            s21_remove_bit(&value_1, 127);
            s21_remove_bit(&value_2, 127);
            s21_add_positive(value_1, value_2, result);
            s21_set_bit(result, 127);
        } else {  // Числа с разными знаками
            s21_decimal abs_value_1 = value_1;
            s21_decimal abs_value_2 = value_2;
            if (sign_1) s21_remove_bit(&abs_value_1, 127);
            if (sign_2) s21_remove_bit(&abs_value_2, 127);

            if (s21_is_greater(abs_value_1, abs_value_2)) {
                s21_sub_positive(abs_value_1, abs_value_2, result);
                if (sign_1) s21_set_bit(result, 127);
            } else {
                s21_sub_positive(abs_value_2, abs_value_1, result);
                if (sign_2) s21_set_bit(result, 127);
            }
        }
    } else {
        status = buffer_overflow(value_1, value_2, PLUS);
        if (result) init_decimal(result);
    }

    return status;
}
