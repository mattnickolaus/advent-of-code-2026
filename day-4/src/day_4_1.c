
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

int badSolution(IntDA barcode) {

  bool min_window_found = false;

  int instruction_count = -1;

  for (size_t win_len = 1; win_len < barcode.count; win_len++) {
    if (0 && win_len == 8) {
      __asm__("int3");
    }

    TwoDIntArray prev_patterns = {0};

    for (size_t i = 0; i < barcode.count; i += win_len) {

      size_t end = (i + (win_len - 1)) < (barcode.count - 1)
                       ? (i + (win_len - 1))
                       : (barcode.count - 1);

      IntDA curr_pattern = {0};
      // adds all the individual elements to the pattern
      for (size_t j = i; j <= end; j++) {
        da_append(&curr_pattern, barcode.items[j]);
      }

      if (prev_patterns.count == 0) {

        da_append(&prev_patterns, curr_pattern);
        continue;
      }

      bool breakOutOfCurrentWindow = false;

      for (size_t pi = 0; pi < prev_patterns.count; pi++) {
        IntDA p = prev_patterns.items[pi];

        size_t k = 0;
        for (; k < curr_pattern.count; k++) {
          if (curr_pattern.items[k] != p.items[k] &&
              (curr_pattern.items[k] != UNKNOWN && p.items[k] != UNKNOWN)) {
            breakOutOfCurrentWindow = true;
            break;
          }
        }

        if (breakOutOfCurrentWindow) {
          break;
        }

        // We successfully reached the end of the barcode at this window len
        if ((pi == (prev_patterns.count - 1)) && (i + k) == barcode.count) {
          min_window_found = true;

          printf("\n!Min-window found:%zu\n", win_len);

          printf("i:%zu\n", i);
          printf("k:%zu\n", k);

          printf("breakOutOfCurrentWindow:%s\n",
                 breakOutOfCurrentWindow ? "true" : "false");

          printf("Current :[");
          da_for_each(&curr_pattern, n) { printf("%d", *n); }
          printf("]\n");

          printf("Previous:\n");
          da_for_each(&prev_patterns, p) {
            printf("[");
            da_for_each(p, n) { printf("%d", *n); }
            printf("]\n");
          }
        }
      }

      if (breakOutOfCurrentWindow || min_window_found) {
        break;
      }

      da_append(&prev_patterns, curr_pattern);
    }

    if (min_window_found) {
      instruction_count = win_len;
      break;
    }
  }

  return instruction_count;
}

int shortestInstructionLength(IntDA barcode) {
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

// #define INPUT_FILE_PATH "./day_4_1_input.txt"
#define INPUT_FILE_PATH "./day_4_1_sample_input.txt"

int main(void) {
  TwoDIntArray inputValues = {0};

  bool suc = readFileIntoArray(INPUT_FILE_PATH, &inputValues);
  if (!suc) {
    printf("Failed to read file\n");
    return 1;
  }

  /*
   * window_len = 3
   *
   *  i = 0
   * [0 : (3-1)]
   *  [ ][ ][ ][
   *  0123456789
      rgbrgbrgbr


      ?rv

      len = 5
      i = 5

      o?yv?o?y
      [   ][   ]
      o??v???y
      20060003

      01234567

      ??bg?v??
      ??b?????
      ???
   *
   *
      y???oogr
   *
   * */
  //

  __asm__("int3");
  int total_instructions = 0;
  da_for_each(&inputValues, barcode) {

    int instruction_count = shortestInstructionLength(*barcode);

    da_for_each(barcode, n) { printf("%d", *n); }
    printf("\n");

    printf("\tinstruction_count: %d\n", instruction_count);

    total_instructions += instruction_count;
  }

  // Input: 3941 lines of max of 8 chars
  printf("Figure out the fewest number of instructions required to reprint "
         "each barcode in the list. What is the total number of required "
         "instructions?\n");
  printf("\tTotal Instruction Count:%d\n", total_instructions);
}
