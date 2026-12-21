
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MUTIL_IMPLEMENTATION
#define MUTIL_STRIP_PREFIX
#include "mutil.h"

typedef struct {
  int *items;
  size_t capacity;
  size_t count;
} IntDA;

typedef struct {
  IntDA *items;
  size_t capacity;
  size_t count;
} TwoDIntArray;

enum hashedROYGBV { UNKNOWN, RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET };

int hashROYGBVInput(char c) {
  int hashed = -1;
  switch (c) {
  case '?':
    hashed = UNKNOWN;
    break;
  case 'r':
    hashed = RED;
    break;
  case 'o':
    hashed = ORANGE;
    break;
  case 'y':
    hashed = YELLOW;
    break;
  case 'g':
    hashed = GREEN;
    break;
  case 'b':
    hashed = BLUE;
    break;
  case 'v':
    hashed = VIOLET;
    break;
  default:
    printf("Invalid character - not roygbv");
    hashed = -1;
    break;
  }

  return hashed;
}

void stripNewline(char *buffer) { buffer[strcspn(buffer, "\n")] = '\0'; }
void stripCarriageReturn(char *buffer) { buffer[strcspn(buffer, "\r")] = '\0'; }

bool parseIntArrayFromString(char *v, IntDA *ia) {
  int len = strlen(v);
  if (len == 0) {
    printf("String passed to parseIntArrayFromString is empty: '%s'", v);
    return false;
  }

  for (int i = 0; i < len; i++) {
    char c = v[i];

    int hashed = hashROYGBVInput(c);
    if (hashed == -1) {
      return false;
    }
    da_append(ia, hashed);
  }

  return true;
}

#define BUFFER_SIZE_LIMIT 1024

bool readFileIntoArray(char *filePath, TwoDIntArray *inputValues) {

  FILE *file = fopen(filePath, "r");
  if (file == NULL) {
    perror("Error opening data file\n");
    return false;
  }

  char buffer[BUFFER_SIZE_LIMIT];

  while (fgets(buffer, BUFFER_SIZE_LIMIT, file) != NULL) {
    stripNewline(buffer);
    stripCarriageReturn(buffer);

    char *str_val = buffer;
    printf("String: %s\n", str_val);
  }
  fclose(file);

  return true;
}

int shortestInstructionLength(IntDA barcode) {
  size_t n = barcode.count;

  for (size_t p = 1; p <= n; ++p) {
    int works = 1;

    for (size_t r = 0; r < p && works; ++r) {
      int known = 0;

      for (size_t i = r; i < n; i += p) {
        int c = barcode.items[i];

        if (c == UNKNOWN)
          continue;

        if (known && c != known) {
          works = 0;
          break;
        }

        known = c;
      }
    }

    if (works)
      return (int)p;
  }

  return (int)n;
}

// #define INPUT_FILE_PATH "./day_5_1_input.txt"
#define INPUT_FILE_PATH "./day_5_1_sample_input.txt"

int main(void) {
  TwoDIntArray inputValues = {0};

  bool suc = readFileIntoArray(INPUT_FILE_PATH, &inputValues);
  if (!suc) {
    printf("Failed to read file\n");
    return 1;
  }

  printf(
      "Considering just the buttons on the Elves' fancy microwave, what is the "
      "sum of every number reachable in at most three button presses?\n");

  printf("\tTotal Instruction Count:\n");
}
