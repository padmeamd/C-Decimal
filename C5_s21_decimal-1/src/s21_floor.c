#include "s21_decimal.h"

int s21_floor(s21_decimal value, s21_decimal *result) {
  other_result status = OTHER_OK;

  if (result) {
    init_decimal(result);

    int sign = s21_get_sign(value);
    s21_decimal one_val = {{1, 0, 0, 0}};
    s21_decimal tmp_val = {{0, 0, 0, 0}};

    s21_truncate(value, &tmp_val);
    if (sign) {
      s21_sub(tmp_val, one_val, result);
    } else {
      *result = tmp_val;
    }
  } else {
    status = OTHER_ERROR;
  }
  return status;
}
