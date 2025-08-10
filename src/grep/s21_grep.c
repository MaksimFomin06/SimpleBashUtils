#include <getopt.h>
#include <regex.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool e, i, v, c, l, n, h, s, o;
  char patterns[1024], filename[1024];
} Flags;

void AddPattern(Flags *flags, char *pattern, int *pattern_count);
void ReadPatternsFromFile(Flags *flags, char *filename, int *pattern_count);
void ProcessFlag(Flags *flags, int c);
Flags ReadFlags(int argc, char *argv[]);
void PrintMatch(Flags flags, char *filename, int line_num, char *line,
                int multi_files);
void ProcessFile(FILE *file, char *filename, Flags flags, int multi_files);

int main(int argc, char *argv[]) {
  Flags flags = ReadFlags(argc, argv);
  int multi_files = optind < argc - 1;
  if (optind >= argc)
    ProcessFile(stdin, "", flags, 0);
  else
    for (int i = optind; i < argc; i++) {
      FILE *file = fopen(argv[i], "r");
      if (!file) {
        if (!flags.s) perror(argv[i]);
        continue;
      }
      strcpy(flags.filename, argv[i]);
      ProcessFile(file, argv[i], flags, multi_files);
      fclose(file);
    }
  return 0;
}

void AddPattern(Flags *flags, char *pattern, int *pattern_count) {
  if (*pattern_count > 0) strcat(flags->patterns, "|");
  strcat(flags->patterns, pattern);
  (*pattern_count)++;
}

void ReadPatternsFromFile(Flags *flags, char *filename, int *pattern_count) {
  FILE *file = fopen(filename, "r");
  if (file) {
    char line[1024];
    while (fgets(line, sizeof(line), file)) {
      line[strcspn(line, "\n")] = '\0';
      AddPattern(flags, line, pattern_count);
    }
    fclose(file);
  }
}

void ProcessFlag(Flags *flags, int c) {
  switch (c) {
    case 'e':
      flags->e = true;
      break;
    case 'i':
      flags->i = true;
      break;
    case 'v':
      flags->v = true;
      break;
    case 'c':
      if (!flags->l) flags->c = true;
      break;
    case 'l':
      flags->l = true;
      flags->c = false;
      break;
    case 'n':
      flags->n = true;
      break;
    case 'h':
      flags->h = true;
      break;
    case 's':
      flags->s = true;
      break;
    case 'o':
      flags->o = true;
      break;
    case '?':
      if (!flags->s) fprintf(stderr, "Unknown option\n");
      exit(1);
  }
}

Flags ReadFlags(int argc, char *argv[]) {
  struct option longOptions[] = {
      {"ignore-case", 0, NULL, 'i'}, {"invert-match", 0, NULL, 'v'},
      {"count", 0, NULL, 'c'},       {"files-with-matches", 0, NULL, 'l'},
      {"line-number", 0, NULL, 'n'}, {"no-filename", 0, NULL, 'h'},
      {"no-messages", 0, NULL, 's'}, {NULL, 0, NULL, 0}};
  Flags flags = {0};
  int pattern_count = 0;

  for (int c; (c = getopt_long(argc, argv, "e:ivclnhsof:", longOptions,
                               NULL)) != -1;) {
    ProcessFlag(&flags, c);
    if (c == 'e') AddPattern(&flags, optarg, &pattern_count);
    if (c == 'f') ReadPatternsFromFile(&flags, optarg, &pattern_count);
  }

  if (!flags.e && optind < argc && !pattern_count)
    strcpy(flags.patterns, argv[optind++]);
  return flags;
}

void PrintMatch(Flags flags, char *filename, int line_num, char *line,
                int multi_files) {
  if (!flags.h && multi_files) printf("%s:", filename);
  if (flags.n) printf("%d:", line_num);
  printf("%s", line);
  if (line[strlen(line) - 1] != '\n') printf("\n");
}

void ProcessFile(FILE *file, char *filename, Flags flags, int multi_files) {
  regex_t regex;
  int cflags = REG_EXTENDED | (flags.i ? REG_ICASE : 0);
  if (regcomp(&regex, flags.patterns, cflags)) {
    if (!flags.s) fprintf(stderr, "Failed to compile regex\n");
    return;
  }
  char line[1024];
  int line_num = 0, match_count = 0;
  bool printed = false;
  while (fgets(line, sizeof(line), file)) {
    line_num++;
    regmatch_t matches[1];
    bool matched = regexec(&regex, line, 1, matches, 0) == 0;
    if (flags.v) matched = !matched;
    if (!matched) continue;
    match_count++;
    if (flags.l) {
      if (!printed) printf("%s\n", filename);
      printed = true;
      break;
    }
    if (flags.c) continue;
    if (flags.o && !flags.v)
      for (char *ptr = line; regexec(&regex, ptr, 1, matches, 0) == 0;
           ptr += matches[0].rm_eo) {
        if (matches[0].rm_so == -1) break;
        PrintMatch(flags, filename, line_num, ptr + matches[0].rm_so,
                   multi_files);
      }
    else
      PrintMatch(flags, filename, line_num, line, multi_files);
  }
  if (flags.c) {
    if (!flags.h && multi_files) printf("%s:", filename);
    printf("%d\n", flags.l ? (match_count ? 1 : 0) : match_count);
  }
  regfree(&regex);
}