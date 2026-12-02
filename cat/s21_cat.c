#include <stdio.h>
#include <string.h>

int print_file(char *filename, int flag_n, int flag_b, int flag_s, int flag_E,
               int flag_T, int flag_v, int *line_number, int *new_line,
               int *check_empty_count);

int main(int argc, char *argv[]) {
  /* отладочный раздел
  printf("\n===========Отладочная информация===========\n");
  printf("argc= %d\n", argc);

  for (int count = 0; count < argc; count++) {
    printf("argv[%d] = %s\n", count, argv[count]);
  }
  printf("===========Отладочная информация===========\n\n");
   отладочный раздел */

  int exit_status = 0;
  int flag_n = 0;
  int flag_b = 0;
  int flag_s = 0;
  int flag_E = 0;
  int flag_T = 0;
  int flag_v = 0;  // используется для v, e, t
  int line_number = 1;
  int new_line = 1;
  int check_empty_count = 1;  // Счетчик проверки пустых строк

  for (int i = 1; i < argc; i++) {
    if (*argv[i] == '-') {
      if (strcmp(argv[i], "-n") == 0) {
        flag_n = 1;
      } else if (strcmp(argv[i], "-b") == 0) {
        flag_b = 1;
      } else if (strcmp(argv[i], "-s") == 0) {
        flag_s = 1;
      } else if (strcmp(argv[i], "-E") == 0) {
        flag_E = 1;
      } else if (strcmp(argv[i], "-T") == 0) {
        flag_T = 1;
      } else if (strcmp(argv[i], "-v") == 0) {
        flag_v = 1;
      } else if (strcmp(argv[i], "-e") == 0) {
        flag_v = 1;
        flag_E = 1;
      } else if (strcmp(argv[i], "-t") == 0) {
        flag_v = 1;
        flag_T = 1;
      } else {
        printf("Введен не действительный флаг\n");
        exit_status = 1;
      }
    }
  }

  if (exit_status == 0) {
    int file_found = 0;

    for (int i = 1; i < argc; i++) {
      if (*argv[i] != '-') {
        file_found = 1;

        if (print_file(argv[i], flag_n, flag_b, flag_s, flag_E, flag_T, flag_v,
                       &line_number, &new_line, &check_empty_count) == 1) {
          exit_status = 1;
        }
      }
    }

    if (file_found == 0) {
      printf("Не передан файл для чтения\n");
      exit_status = 1;
    }
  }

  return exit_status;
}

int print_file(char *filename, int flag_n, int flag_b, int flag_s, int flag_E,
               int flag_T, int flag_v, int *line_number, int *new_line,
               int *check_empty_count) {
  int exit_status = 0;
  FILE *file = fopen(filename, "r");

  if (file == NULL) {
    printf("Ошибка открытия файла\n");
    exit_status = 1;

  } else {
    // printf("Файл открыт\n");
    int ch = fgetc(file);

    while (ch != EOF) {
      int skip_char = 0;

      if (ch == '\n') {
        (*check_empty_count)++;
      } else {
        *check_empty_count = 0;
      }

      if (flag_s == 1 && *check_empty_count > 2) {
        skip_char = 1;
      }

      if ((flag_n == 1 || flag_b == 1) && *new_line == 1 &&
          !(flag_b == 1 && ch == '\n') && skip_char == 0) {
        printf("%6d\t", *line_number);
        (*line_number)++;
        *new_line = 0;
      }

      if (flag_E == 1 && ch == '\n' && skip_char == 0) {
        printf("$");
      }

      if (ch == '\n') {
        *new_line = 1;
      }

      if (skip_char == 0 && flag_v == 1 && ch >= 0 && ch <= 31 && ch != '\n' &&
          ch != '\t') {
        putchar('^');
        putchar(ch + 64);
      }

      else if (skip_char == 0 && flag_v == 1 && ch == 127) {
        putchar('^');
        putchar('?');
      }

      else if (skip_char == 0 && flag_v == 1 && ch > 127) {
        int cur_code = ch - 128;
        putchar('M');
        putchar('-');

        cur_code <= 31   ? printf("^%c", cur_code + 64)
        : cur_code < 127 ? putchar(cur_code)
                         : printf("^?");
      }

      else if (skip_char == 0 && flag_T == 1 && ch == '\t') {
        printf("^I");
      }

      else if (skip_char == 0) {
        putchar(ch);
      }

      ch = fgetc(file);
    }
    fclose(file);
  }

  return exit_status;
}