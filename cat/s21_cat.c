#include <stdio.h>
#include <string.h>

int print_file(char *filename, int flag_n, int flag_b, int *line_number,
               int *new_line);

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
  int line_number = 1;
  int new_line = 1;

  for (int i = 1; i < argc; i++) {
    if (*argv[i] == '-') {
      if (strcmp(argv[i], "-n") == 0) {
        flag_n = 1;
      } else if (strcmp(argv[i], "-b") == 0) {
        flag_b = 1;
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

        if (print_file(argv[i], flag_n, flag_b, &line_number, &new_line) == 1) {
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

int print_file(char *filename, int flag_n, int flag_b, int *line_number,
               int *new_line) {
  int exit_status = 0;
  FILE *file = fopen(filename, "r");

  if (file == NULL) {
    printf("Ошибка открытия файла\n");
    exit_status = 1;

  } else {
    // printf("Файл открыт\n");
    int ch = fgetc(file);

    while (ch != EOF) {
      if ((flag_n == 1 || flag_b == 1) && *new_line == 1 &&
          !(flag_b == 1 && ch == '\n')) {
        printf("%6d\t", *line_number);
        (*line_number)++;
        *new_line = 0;
      }
      if (ch == '\n') {
        *new_line = 1;
      }
      putchar(ch);
      ch = fgetc(file);
    }
    fclose(file);
  }

  return exit_status;
}