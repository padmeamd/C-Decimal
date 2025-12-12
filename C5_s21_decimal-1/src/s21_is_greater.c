#include "s21_decimal.h"

// Проверяет, является ли первое число больше второго
int s21_is_greater(s21_decimal dec1, s21_decimal dec2) {
    return !s21_is_less_or_equal(dec1, dec2);
}