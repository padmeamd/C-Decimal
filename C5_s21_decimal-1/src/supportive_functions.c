#include "s21_decimal.h"

// БАЗОВЫЕ ВСПОМОГАТЕЛЬНЫЕ
void s21_set_sign(s21_decimal *decimal) { decimal->bits[3] = decimal->bits[3] | 1u << 31; }

// 
void s21_set_scale(s21_decimal *decimal, int scale) {
  int sign = 0;
  sign = s21_get_sign(*decimal);
  decimal->bits[3] = 0;
  scale <<= 16;
  decimal->bits[3] = scale | decimal->bits[3];
  if (sign) s21_set_sign(decimal);
}

void add_char_to_beginning(char *str, char ch) {
  char temp[2] = {ch, '\0'};
  strcat(temp, str);
  strcpy(str, temp);
}

int s21_is_negative(int src) { return (src < 0); }

int s21_set_bit(s21_decimal *num, int place) {
  unsigned int mask = 1u << (place % 32);
  return num->bits[place / 32] = num->bits[place / 32] | mask;
}

int s21_remove_bit(s21_decimal *num, int place) {
  unsigned int mask = 1u << (place % 32);
  return num->bits[place / 32] = num->bits[place / 32] & ~mask;
}

// Получаем бит
int s21_get_bit(s21_decimal decimal, int i){ 
    return decimal.bits[i/32] & (1u << i % 32);
}

// Получает степень числа
int s21_get_scale(s21_decimal decimal) {
  int mask = 127 << 16;
  int scale = (mask & decimal.bits[3]) >> 16;
  return scale;
}

// Получает знак числа
int s21_get_sign(s21_decimal decimal){
  int res = -1;
  if ((decimal.bits[3] & (1 << 31)) == 0) { 
    res = 0;  // если положительный
  } else {
    res = 1;  // если отрицательный
  }
  return res;
}

// Копирует децимал
void s21_cpy_decimal(s21_decimal *src, s21_decimal *dst) {
  for (int place = LOW; place <= SCALE; place++) {
    dst->bits[place] = src->bits[place];
  }
}

bool is_null_decimal(s21_decimal num) {
  bool status = false;
  if (num.bits[0] == 0 && num.bits[1] == 0 && num.bits[2] == 0) {
    status = true;
  }
  return status;
}

//ВСПОМОГАТЕЛЬНЫЕ ДЛЯ СРАВНЕНИЯ
int s21_easy_compare(s21_decimal dec1,
                     s21_decimal dec2) {  // для сравнения положительных чисел
  int res = -1;
  int bit1 = 0;
  int bit2 = 0;
  if (s21_get_scale(dec1) > 0 || s21_get_scale(dec2) > 0) {
    eq_scale(&dec1, &dec2);
  }
  for (int i = 95; i >= 0 && (res != 0 || res != 1); i--) {
    bit1 = s21_get_bit(dec1, i);
    bit2 = s21_get_bit(dec2, i);
    if (bit1 > bit2) {
      res = 0;  // сравниваем, что меньше, поэтому в данном случае 0 - false
      break;
    } else if (bit1 < bit2) {
      res = 1;
      break;
    } else {
      res = 0;
    }
  }
  return res;
}

int s21_equal_compare(s21_decimal bit1, s21_decimal bit2) {
  int res = -1;
  if (s21_get_scale(bit1) > 0 || s21_get_scale(bit2) > 0) {
    eq_scale(&bit1, &bit2);
  }
  if (bit1.bits[3] == bit2.bits[3]) {
    if (bit1.bits[2] == bit2.bits[2]) {
      if (bit1.bits[1] == bit2.bits[1]) {
        if (bit1.bits[0] == bit2.bits[0]) {
          res = 1; 
        } else {
          res = 0; 
        }
      } else {
        res = 0;
      }
    } else {
      res = 0;
    }
  } else {
    res = 0;
  }
  return res;
}

//ОСТАЛЬНЫЕ

void init_decimal(s21_decimal *decimla_num) {
  memset(&(decimla_num->bits), 0, sizeof(decimla_num->bits));
}

// Выравнивание scales
void eq_scale(s21_decimal *dst1, s21_decimal *dst2) {
  unsigned int scale1 = s21_get_scale(*dst1);
  unsigned int scale2 = s21_get_scale(*dst2);
  s21_decimal ten = {{0, 0, 0, 0}};
  s21_decimal tmp = {{0, 0, 0, 0}};
  if (scale1 > scale2) {
    s21_set_scale(dst2, 0);
    for (int i = scale1 - scale2; i > 0; i--) {
      s21_from_int_to_decimal(10, &ten);
      s21_mul(*dst2, ten, &tmp);
      *dst2 = tmp;
    }
    s21_set_scale(dst2, scale1);
  }
  if (scale1 < scale2) {
    s21_set_scale(dst1, 0);
    for (int i = scale2 - scale1; i > 0; i--) {
      s21_from_int_to_decimal(10, &ten);
      s21_mul(*dst1, ten, &tmp);
      *dst1 = tmp;
    }
    s21_set_scale(dst1, scale2);
  }
}

// Для mul
void make_lower_scale(s21_decimal *val) {
  if (s21_get_scale(*val) > 0) {
    int scale_retruned = s21_get_scale(*val);
    int sign = s21_get_sign(*val);
    s21_set_scale(val, 0);
    s21_remove_bit(val, 127);
    s21_decimal tmp_mult = {{10, 0, 0, 0}};
    s21_decimal tmp_res = {{0, 0, 0, 0}};
    s21_decimal tmp_val = {{0, 0, 0, 0}};
    s21_mod(*val, tmp_mult, &tmp_res);

    while (is_null_decimal(tmp_res) && scale_retruned > 0) {
      s21_div(*val, tmp_mult, &tmp_val);
      scale_retruned--;
      s21_cpy_decimal(&tmp_val, val);
    }

    s21_set_scale(val, scale_retruned);
    if (sign) {
      s21_set_bit(val, 127);
    }
  }
}

int buffer_overflow(s21_decimal val_1, s21_decimal val_2, operator oper) {
  arith_result status = OK;

  if (oper == PLUS) {
    long long int res =
        (long long int)val_1.bits[HIGH] + (long long int)val_2.bits[HIGH];
    if (res > MAX_BITS_VAL) {
      status = INF;
      if (s21_get_bit(val_1, 127) == 1 && s21_get_bit(val_2, 127) == 1) {
        status = MIN_INF;
      }
    }
  } else if (oper == MIN) {
    long long int res = 0;
    if ((s21_get_sign(val_1) && !s21_get_sign(val_2)) ||
        (!s21_get_sign(val_1) && s21_get_sign(val_2))) {
      res = (long long int)val_1.bits[HIGH] + (long long int)val_2.bits[HIGH];
    } else {
      res = (long long int)val_1.bits[HIGH] - (long long int)val_2.bits[HIGH];
    }
    if (res > MAX_BITS_VAL) {
      status = INF;
      if (s21_get_bit(val_1, 127) == 1 && s21_get_bit(val_2, 127) == 1) {
        status = MIN_INF;
      }
    }
    // нужно дописать как в муле
  } else if (oper == MUL) {
    int i = 95;
    int j = 95;
    while (s21_get_bit(val_1, i) != 1 && i != 0) {
      i--;
    }
    while (s21_get_bit(val_2, j) == 0 && j != 0) {
      j--;
    }
    if (i + j >= 96) {
      if ((s21_get_sign(val_1) == 1 && s21_get_sign(val_2) == 0) ||
          (s21_get_sign(val_1) == 0 && s21_get_sign(val_2) == 1)) {
        status = MIN_INF;
      } else {
        status = INF;
      }
    }
  } else if (oper == DIV) {
    if (is_null_decimal(val_1)) {
      status = INF;
    } else if (is_null_decimal(val_2)) {
      status = DIV_BY_ZERO;
    } else {
      int i = 95;
      int j = 95;
      while (s21_get_bit(val_1, i) != 1 && i != 0) {
        i--;
      }
      while (s21_get_bit(val_2, j) == 0 && j != 0) {
        j--;
      }
      if (i + j >= 96 && (s21_get_scale(val_2) > 0)) {
        if ((s21_get_sign(val_1) == 1 && s21_get_sign(val_2) == 0) ||
            (s21_get_sign(val_1) == 0 && s21_get_sign(val_2) == 1)) {
          status = MIN_INF;
        } else {
          status = INF;
        }
      }
    }
  }

  return status;
}

// Остаток
int s21_mod(s21_decimal value_1, s21_decimal value_2, s21_decimal *result) {
  arith_result status = OK;

  if (result && !is_null_decimal(value_2)) {
    int sign = 0;
    if (s21_get_scale(value_1) + s21_get_scale(value_2) > 0) {
      format_div(&value_1, &value_2);
    }
    if ((s21_get_sign(value_1) == 1 || s21_get_sign(value_2) == 1)) {
      sign = 1;
    }
    s21_remove_bit(&value_1, 127);
    s21_remove_bit(&value_2, 127);

    eq_scale(&value_1, &value_2);

    if (s21_is_less(value_1, value_2)) {
      s21_cpy_decimal(&value_1, result);
    } else if (s21_is_equal(value_1, value_2)) {
      result->bits[LOW] = 0;
    } else if (value_2.bits[LOW] == 1 && value_2.bits[MID] == 0 &&
               value_2.bits[HIGH] == 0) {
      result->bits[LOW] = 0;
    } else {
      char val_1_string[255] = {'\0'};
      char ostatok_string[255] = {'\0'};
      s21_decimal ostatok;
      init_decimal(&ostatok);

      s21_decimal_to_string(val_1_string, value_1);

      int cnt_shift = 0;
      for (; s21_is_less(s21_string_to_decimal(ostatok_string), value_2);
           cnt_shift++) {
        ostatok_string[cnt_shift] = val_1_string[cnt_shift];
      }
      memmove(val_1_string, val_1_string + cnt_shift, strlen(val_1_string));

      do {
        s21_sub(s21_string_to_decimal(ostatok_string), value_2, &ostatok);

        memset(ostatok_string, '\0', sizeof(ostatok_string));
        if (!is_null_decimal(ostatok)) {
          s21_decimal_to_string(ostatok_string, ostatok);
        }

        while (s21_is_less(ostatok, value_2)) {
          strncat(ostatok_string, val_1_string, 1);
          memmove(val_1_string, val_1_string + 1, strlen(val_1_string));
          ostatok = s21_string_to_decimal(ostatok_string);

          if ((is_null_decimal(s21_string_to_decimal(val_1_string)) &&
               is_null_decimal(ostatok)) ||
              !strlen(val_1_string)) {
            break;
          }
        }
      } while (s21_is_greater_or_equal(ostatok, value_2));
      s21_cpy_decimal(&ostatok, result);
      if (sign) {
        s21_set_bit(result, 127);
      }
    }
  } else {
    status = ERR;
  }

  return status;
}

int format_div(s21_decimal *val_1, s21_decimal *val_2) {  // returned our scale
  int scale = 0;
  if (s21_get_scale(*val_1) == 0 && s21_get_scale(*val_2) > 0) {
    scale = s21_get_scale(*val_2);
    int sign_1 = s21_get_sign(*val_1);
    s21_decimal tmp_mul = {{(int)pow(10, scale), 0, 0, 0}};
    s21_decimal tmp_v_1 = {{0, 0, 0, 0}};

    s21_set_scale(val_1, 0);
    s21_mul(*val_1, tmp_mul, &tmp_v_1);
    s21_cpy_decimal(&tmp_v_1, val_1);
    if (sign_1) {
      s21_set_bit(val_1, 127);
    }
    s21_set_scale(val_2, 0);
  } else if (s21_get_scale(*val_1) > 0 && s21_get_scale(*val_2) == 0) {
    scale = s21_get_scale(*val_1);
    int sign_1 = s21_get_sign(*val_1);
    s21_decimal tmp_mul = {{(int)pow(10, scale), 0, 0, 0}};
    s21_decimal tmp_v_2 = {{0, 0, 0, 0}};

    s21_set_scale(val_2, 0);
    s21_mul(*val_2, tmp_mul, &tmp_v_2);
    s21_cpy_decimal(&tmp_v_2, val_2);
    if (sign_1) {
      s21_set_bit(val_2, 127);
    }
    s21_set_scale(val_1, 0);
  } else if (s21_get_scale(*val_1) > 0 && s21_get_scale(*val_2) > 0) {
    int sign_1 = s21_get_sign(*val_1);
    int sign_2 = s21_get_sign(*val_2);
    s21_decimal tmp_mul_v1 = {
        {(s21_get_scale(*val_2) > 0) ? (int)pow(10, s21_get_scale(*val_2)) : 1,
         0, 0, 0}};
    s21_decimal tmp_mul_v2 = {
        {(s21_get_scale(*val_1) > 0) ? (int)pow(10, s21_get_scale(*val_1)) : 1,
         0, 0, 0}};
    int first = (int)pow(10, s21_get_scale(*val_1));
    s21_decimal tmp_v_1 = {{0, 0, 0, 0}};
    s21_decimal tmp_v_2 = {{0, 0, 0, 0}};

    s21_set_scale(val_1, 0);
    s21_mul(*val_1, tmp_mul_v1, &tmp_v_1);
    s21_cpy_decimal(&tmp_v_1, val_1);
    if (sign_1) {
      s21_set_bit(val_1, 127);
    }
    tmp_mul_v2.bits[0] = first;
    s21_set_scale(val_2, 0);
    s21_mul(*val_2, tmp_mul_v2, &tmp_v_2);
    s21_cpy_decimal(&tmp_v_2, val_2);
    if (sign_2) {
      s21_set_bit(val_1, 127);
    }
  }
  return 0;
}

void s21_decimal_to_string(char *dst, s21_decimal src) {
  if (dst) {
    bool flag = false;
    char tmp[255] = {'\0'};
    int lenght = 0;
    for (int cnt = 95; cnt >= 0; cnt--) {  // 95
      if (s21_get_bit(src, cnt)) {
        tmp[cnt] = '1';
        flag = true;
        lenght++;
      } else {
        if (flag) {
          tmp[cnt] = '0';
          lenght++;
        }
      }
    }

    if (lenght == 0) {
      dst[0] = '0';
    }

    for (size_t i = 0, j = strlen(tmp) - 1; i < strlen(tmp);
         i++, j--) {  // разворачиваем строку
      dst[i] = tmp[j];
    }
  }
}




// ADD TO PROJ
s21_decimal s21_string_to_decimal(char *string) {
  s21_decimal result;
  init_decimal(&result);

  char tmp[255] = {'\0'};
  for (size_t i = 0, j = strlen(string) - 1; i < strlen(string);
       i++, j--) {  // разворачиваем строку
    tmp[i] = string[j];
  }

  for (int cnt = 0; cnt < 96; cnt++) {
    if (tmp[cnt] == '1') {
      s21_set_bit(&result, cnt);
    } else {
      s21_remove_bit(&result, cnt);
    }
  }

  return result;
}
