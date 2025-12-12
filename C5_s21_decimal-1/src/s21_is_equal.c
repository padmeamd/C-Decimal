#include "s21_decimal.h"


int s21_is_equal(s21_decimal bit1, s21_decimal bit2) {  // равно
  int res = -1;
  int sign1 = s21_get_sign(bit1);
  int sign2 = s21_get_sign(bit2);
  if (sign1 == sign2) {
    res = s21_equal_compare(bit1, bit2);
  } else {
    res = 0;
  }
  return res;
}

