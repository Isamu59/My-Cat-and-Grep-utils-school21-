#include <stdio.h>
#include <string.h>

struct CatFlags {
  int flag_n;
  int flag_b;
  int flag_s;
  int flag_E;
  int flag_T;
  int flag_v;  // используется для v, e, t
};

int set_falag(struct CatFlags *flags, int argc, char *argv[]);
int print_file(char *filename, struct CatFlags flags, int *line_number,
               int *new_line, int *check_empty_count);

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
  struct CatFlags flags = {0};
  int line_number = 1;
  int new_line = 1;
  int check_empty_count = 1;  // Счетчик проверки пустых строк

  exit_status = set_falag(&flags, argc, argv);

  if (exit_status == 0) {
    int file_found = 0;

    for (int i = 1; i < argc; i++) {
      if (*argv[i] != '-') {
        file_found = 1;

        if (print_file(argv[i], flags, &line_number, &new_line,
                       &check_empty_count) == 1) {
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

int set_falag(struct CatFlags *flags, int argc, char *argv[]) {
  int exit_status = 0;
  for (int i = 1; i < argc; i++) {
    if (*argv[i] == '-') {
      if (strcmp(argv[i], "-n") == 0 || strcmp(argv[i], "--number") == 0) {
        flags->flag_n = 1;
      } else if (strcmp(argv[i], "-b") == 0 ||
                 strcmp(argv[i], "--number-nonblank") == 0) {
        flags->flag_b = 1;
      } else if (strcmp(argv[i], "-s") == 0 ||
                 strcmp(argv[i], "--squeeze-blank") == 0) {
        flags->flag_s = 1;
      } else if (strcmp(argv[i], "-E") == 0 ||
                 strcmp(argv[i], "--show-ends") == 0) {
        flags->flag_E = 1;
      } else if (strcmp(argv[i], "-T") == 0 ||
                 strcmp(argv[i], "--show-tabs") == 0) {
        flags->flag_T = 1;
      } else if (strcmp(argv[i], "-v") == 0 ||
                 strcmp(argv[i], "--show-nonprinting") == 0) {
        flags->flag_v = 1;
      } else if (strcmp(argv[i], "-e") == 0) {
        flags->flag_v = 1;
        flags->flag_E = 1;
      } else if (strcmp(argv[i], "-t") == 0) {
        flags->flag_v = 1;
        flags->flag_T = 1;
      } else {
        printf("Введен не действительный флаг\n");
        exit_status = 1;
      }
    }
  }
  return exit_status;
}

int print_file(char *filename, struct CatFlags flags, int *line_number,
               int *new_line, int *check_empty_count) {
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

      if (flags.flag_s == 1 && *check_empty_count > 2) {
        skip_char = 1;
      }

      if ((flags.flag_n == 1 || flags.flag_b == 1) && *new_line == 1 &&
          !(flags.flag_b == 1 && ch == '\n') && skip_char == 0) {
        printf("%6d\t", *line_number);
        (*line_number)++;
        *new_line = 0;
      }

      if (flags.flag_E == 1 && ch == '\n' && skip_char == 0) {
        printf("$");
      }

      if (ch == '\n') {
        *new_line = 1;
      }

      if (skip_char == 0 && flags.flag_v == 1 && ch >= 0 && ch <= 31 &&
          ch != '\n' && ch != '\t') {
        putchar('^');
        putchar(ch + 64);
      }

      else if (skip_char == 0 && flags.flag_v == 1 && ch == 127) {
        putchar('^');
        putchar('?');
      }

      else if (skip_char == 0 && flags.flag_v == 1 && ch > 127) {
        int cur_code = ch - 128;
        putchar('M');
        putchar('-');

        cur_code <= 31   ? printf("^%c", cur_code + 64)
        : cur_code < 127 ? putchar(cur_code)
                         : printf("^?");
      }

      else if (skip_char == 0 && flags.flag_T == 1 && ch == '\t') {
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