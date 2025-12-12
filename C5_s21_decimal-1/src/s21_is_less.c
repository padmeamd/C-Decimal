#include "s21_decimal.h"

int s21_is_less(s21_decimal dec1, s21_decimal dec2) {  // меньше
  int res = -1;
  int sign1 = s21_get_bit(dec1, 127);
  int sign2 = s21_get_bit(dec2, 127);
  if (s21_is_equal(dec1, dec2)) {  // если равны друг другу, то false
    res = 0;
  } else if (sign1 > sign2) {  // 1 - отрицательное, 0 - положительное
    res = 1;  // положительное больше отрицательного anyway
  } else if (sign2 > sign1) {
    res = 0;
  } else if (sign1 == 1 &&
             sign2 == 1) {  // если оба числа отрицательные, то больше - то,
                            // которое меньше по значению))
    if (s21_easy_compare(dec1, dec2) == 0) {
      res = 1;
    } else {
      res = 0;
    }       // работаем со степенью
  } else {  // если оба положительные или один равен нулю, то просто сравниваем
    res = s21_easy_compare(dec1, dec2);
  }
  return res;
}