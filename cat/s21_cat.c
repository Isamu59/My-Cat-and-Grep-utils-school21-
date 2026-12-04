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
int set_short_flags(struct CatFlags *flags, char *argument);
int set_long_flags(struct CatFlags *flags, char *argument);
int check_blank(int ch, struct CatFlags *flags, int *check_empty_count);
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
      if (*(argv[i] + 1) == '-') {
        exit_status |= set_long_flags(flags, argv[i]);
      } else {
        exit_status |= set_short_flags(flags, argv[i]);
      }
    }
  }
  return exit_status;
}

int set_short_flags(struct CatFlags *flags, char *argument) {
  int exit_status = 0;
  if (argument[1] == '\0') {
    exit_status = 1;
  }
  for (int i = 1; argument[i] != '\0'; i++) {
    if (argument[i] == 'n') {
      flags->flag_n = 1;
    } else if (argument[i] == 'b') {
      flags->flag_b = 1;
    } else if (argument[i] == 's') {
      flags->flag_s = 1;
    } else if (argument[i] == 'E') {
      flags->flag_E = 1;
    } else if (argument[i] == 'T') {
      flags->flag_T = 1;
    } else if (argument[i] == 'v') {
      flags->flag_v = 1;
    } else if (argument[i] == 'e') {
      flags->flag_v = 1;
      flags->flag_E = 1;
    } else if (argument[i] == 't') {
      flags->flag_v = 1;
      flags->flag_T = 1;
    } else {
      printf("Введен не действительный флаг\n");
      exit_status = 1;
    }
  }
  return exit_status;
}
int set_long_flags(struct CatFlags *flags, char *argument) {
  int exit_status = 0;
  if (strcmp(argument, "--number") == 0) {
    flags->flag_n = 1;
  } else if (strcmp(argument, "--number-nonblank") == 0) {
    flags->flag_b = 1;
  } else if (strcmp(argument, "--squeeze-blank") == 0) {
    flags->flag_s = 1;
  } else if (strcmp(argument, "--show-ends") == 0) {
    flags->flag_E = 1;
  } else if (strcmp(argument, "--show-tabs") == 0) {
    flags->flag_T = 1;
  } else if (strcmp(argument, "--show-nonprinting") == 0) {
    flags->flag_v = 1;
  } else {
    printf("Введен не действительный флаг\n");
    exit_status = 1;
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
    int next_ch = fgetc(file);

    while (ch != EOF) {
      int skip_char = check_blank(ch, &flags, check_empty_count);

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

      else if (skip_char == 0 && flags.flag_E == 1 && ch == '\r' &&
               next_ch == '\n') {
        printf("^M");
      }

      else if (skip_char == 0) {
        putchar(ch);
      }

      ch = next_ch;
      next_ch = fgetc(file);
    }
    fclose(file);
  }

  return exit_status;
}

int check_blank(int ch, struct CatFlags *flags, int *check_empty_count) {
  if (ch == '\n') {
    (*check_empty_count)++;
  } else {
    *check_empty_count = 0;
  }

  return flags->flag_s == 1 && *check_empty_count > 2;
}