#include "s21_decimal.h"

// Вычитание двух положительных десятичных чисел
void s21_sub_positive(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
    int scale_1 = s21_get_scale(value_1);
    int scale_2 = s21_get_scale(value_2);

    // Приведение чисел к одному масштабу
    if (scale_1 != scale_2) {
        int max_scale = (scale_1 > scale_2) ? scale_1 : scale_2;
        s21_set_scale(result, max_scale);

        s21_decimal shift = {{(int)pow(10, abs(scale_1 - scale_2)), 0, 0, 0}};
        if (scale_1 > scale_2) {
            s21_mul(value_2, shift, &value_2);
        } else {
            s21_mul(value_1, shift, &value_1);
        }
    }

    // Вычитание побитно с учетом переноса
    int borrow = 0;
    for (int i = 0; i < 96; i++) {
        int diff = s21_get_bit(value_1, i) - s21_get_bit(value_2, i) - borrow;
        if (diff >= 0) {
            if (diff == 1) s21_set_bit(result, i);
            borrow = 0;
        } else {
            s21_set_bit(result, i);
            borrow = 1;
        }
    }
}