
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

    IntDA ia = {0};
    bool suc = parseIntArrayFromString(str_val, &ia);
    if (!suc) {
      return false;
    }

    da_append(inputValues, ia);
  }
  fclose(file);

  return true;
}

int KMPshortestInstructionLength(IntDA barcode) {
  size_t n = barcode.count;
  if (n == 0)
    return 0;

  int lps[n];
  memset(lps, 0, sizeof(lps));

  size_t length = 0;
  size_t i = 1;

  while (i < n) {
    if (barcode.items[i] == barcode.items[length] ||
        barcode.items[i] == UNKNOWN || barcode.items[length] == UNKNOWN) {
      length++;
      lps[i] = length;
      i++;

    } else {

      if (length != 0) {
        length = lps[length - 1];
      } else {
        lps[i] = 0;
        i++;
      }
    }
  }

  int longest = lps[n - 1];
  int pattern_len = n - longest;

  if (pattern_len <= 0) {
    return n;
  }

  return pattern_len;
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

#define INPUT_FILE_PATH "./day_4_1_input.txt"
// #define INPUT_FILE_PATH "./day_4_1_sample_input.txt"

int main(void) {
  TwoDIntArray inputValues = {0};

  bool suc = readFileIntoArray(INPUT_FILE_PATH, &inputValues);
  if (!suc) {
    printf("Failed to read file\n");
    return 1;
  }

  int total_instructions = 0;
  da_for_each(&inputValues, barcode) {

    int instruction_count = shortestInstructionLength(*barcode);

    /*
    da_for_each(barcode, n) { printf("%d", *n); }
    printf("\n");

    printf("\tinstruction_count: %d\n", instruction_count);
    */

    total_instructions += instruction_count;
  }

  // Input: 3941 lines of max of 8 chars
  printf("Figure out the fewest number of instructions required to reprint "
         "each barcode in the list. What is the total number of required "
         "instructions?\n");
  printf("\tTotal Instruction Count:%d\n", total_instructions);
}
