#include <ctype.h>
#include <getopt.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  bool numberNonBlank;
  bool markEndl;
  bool numberAll;
  bool squeeze;
  bool tab;
  bool printNonPrintable;
} Flags;

Flags CatReadFlags(int argc, char *argv[]);
void ProcessFile(FILE *file, Flags flags, int *lineNumber);
void ProcessChar(int ch, Flags flags, bool *isNewLine, int *lineNumber);

int main(int argc, char *argv[]) {
  Flags flags = CatReadFlags(argc, argv);
  int lineNumber = 1;

  if (optind >= argc) {
    fprintf(stderr, "Use: %s [flags] filename\n", argv[0]);
    return 1;
  }

  for (int i = optind; i < argc; i++) {
    FILE *file = fopen(argv[i], "r");
    if (!file) {
      perror(argv[i]);
      continue;
    }

    ProcessFile(file, flags, &lineNumber);
    fclose(file);
  }

  return 0;
}

Flags CatReadFlags(int argc, char *argv[]) {
  struct option longOptions[] = {{"number-nonblank", 0, NULL, 'b'},
                                 {"number", 0, NULL, 'n'},
                                 {"squeeze-blank", 0, NULL, 's'},
                                 {NULL, 0, NULL, 0}};

  Flags flags = {false, false, false, false, false, false};
  int currentFlag;

  while ((currentFlag =
              getopt_long(argc, argv, "bevEnstT", longOptions, NULL)) != -1) {
    switch (currentFlag) {
      case 'b':
        flags.numberNonBlank = true;
        flags.numberAll = false;
        break;
      case 'e':
        flags.markEndl = flags.printNonPrintable = true;
        break;
      case 'E':
        flags.markEndl = true;
        break;
      case 'n':
        if (!flags.numberNonBlank) {
          flags.numberAll = true;
        }
        break;
      case 's':
        flags.squeeze = true;
        break;
      case 't':
        flags.tab = flags.printNonPrintable = true;
        break;
      case 'T':
        flags.tab = true;
        break;
      case 'v':
        flags.printNonPrintable = true;
        break;
      case '?':
        fprintf(stderr, "%s: uknown option -- %c\n", argv[0], optopt);
        exit(EXIT_FAILURE);
      default:
        break;
    }
  }
  return flags;
}

void ProcessFile(FILE *file, Flags flags, int *lineNumber) {
  int ch;
  bool isNewLine = true;
  int empty_lines = 0;
  int prev_char = '\n';

  while ((ch = fgetc(file)) != EOF) {
    if (flags.squeeze) {
      if (ch == '\n') {
        if (prev_char == '\n') {
          empty_lines++;
          if (empty_lines > 1) {
            continue;
          }
        } else {
          empty_lines = 0;
        }
      }
    }
    prev_char = ch;

    ProcessChar(ch, flags, &isNewLine, lineNumber);
  }
}

void ProcessChar(int ch, Flags flags, bool *isNewLine, int *lineNumber) {
  if (*isNewLine && (flags.numberAll || (flags.numberNonBlank && ch != '\n'))) {
    printf("%6d\t", (*lineNumber)++);
    *isNewLine = false;
  }

  if (flags.printNonPrintable) {
    if (ch == '\n') {
      if (flags.markEndl) putchar('$');
      putchar(ch);
      *isNewLine = true;
    } else if (ch == '\t') {
      if (flags.tab)
        printf("^I");
      else
        putchar(ch);
    } else if (ch < 32) {
      printf("^%c", ch + 64);
    } else if (ch == 127) {
      printf("^?");
    } else if (ch > 127 && ch < 160) {
      printf("M-^%c", ch - 64);
    } else {
      putchar(ch);
    }
  } else {
    if (ch == '\n') {
      if (flags.markEndl) putchar('$');
      putchar(ch);
      *isNewLine = true;
    } else if (ch == '\t' && flags.tab) {
      printf("^I");
    } else {
      putchar(ch);
    }
  }
}