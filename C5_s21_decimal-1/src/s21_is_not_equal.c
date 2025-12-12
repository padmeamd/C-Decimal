#include "s21_decimal.h"

int s21_is_not_equal(s21_decimal bit1, s21_decimal bit2) {  // не равно
  return !s21_is_equal(bit1, bit2);
}