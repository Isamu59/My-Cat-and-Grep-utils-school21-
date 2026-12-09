#define _POSIX_C_SOURCE 200809L
#include <regex.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static int search_file(const char *filename, const char *pattern);
static void search_lines(FILE *file, const regex_t *regex);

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
    regex_t regex;
    int result = regcomp(&regex, pattern, 0);

    if (result != 0) {
      exit_status = 1;
      fprintf(stderr, "Регулярное выражение не подготовлено\n");
    } else {
      search_lines(file, &regex);
      regfree(&regex);
    }
    fclose(file);
  }
  return exit_status;
}

static void search_lines(FILE *file, const regex_t *regex) {
  char *line = NULL;
  size_t size = 0;  // размер буфера
  ssize_t length = 0;

  length = getline(&line, &size, file);

  while (length != -1) {
    if (line[length - 1] == '\n') {
      line[length - 1] = '\0';
    }
    if (regexec(regex, line, 0, NULL, 0) == 0) {
      printf("%s\n", line);
    }

    length = getline(&line, &size, file);
  }

  free(line);
}