#define _POSIX_C_SOURCE 200809L
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int search_file(const char *filename, const char *pattern);

int main(int argc, char *argv[]) {
  int exit_status = 0;

  if (argc >= 3) {
    exit_status = search_file(argv[2], argv[1]);
  } else {
    fprintf(stderr, "Не передан шаблон поиска или имя файла\n");
    exit_status = 1;
  }

  return exit_status;
}

static int search_file(const char *filename, const char *pattern) {
  int exit_status = 0;
  FILE *file = fopen(filename, "r");

  if (file == NULL) {
    fprintf(stderr, "Ошибка открытия файла\n");
    exit_status = 1;

  } else {
    char *line = NULL;
    size_t size = 0;
    ssize_t length = 0;

    regex_t regex;
    int result = regcomp(&regex, pattern, 0);

    if (result != 0) {
      exit_status = 1;
      fprintf(stderr, "Регулярное выражение не подготовлено\n");
    } else {
      length = getline(&line, &size, file);

      while (length != -1) {
        printf("%s", line);
        printf("Длина строки: %zd\n", length);
        printf("Размер буфера: %zu\n", size);
        length = getline(&line, &size, file);
      }
      regfree(&regex);
    }

    free(line);
    fclose(file);
  }
  return exit_status;
}