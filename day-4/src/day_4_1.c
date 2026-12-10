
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
      o??v???y
      ??bg?v??
      ??b?????
      ???
   *
   * */
  //

  // __asm__("int3");
  int total_instructions = 0;
  da_for_each(&inputValues, barcode) {
    bool min_window_found = false;

    int instruction_count = -1;

    for (size_t win_len = 1; win_len < barcode->count; win_len++) {

      // !!!! TO FIX:
      // I need to store the ALL of the previous patterns not just the one
      // before and check ALL of them against the current
      IntDA prev_pattern = {0};
      IntDA curr_pattern = {0};
      for (size_t i = 0; i < barcode->count; i += win_len) {

        // adds all the individual elements to the pattern
        size_t end = (i + (win_len - 1)) < barcode->count ? (i + (win_len - 1))
                                                          : barcode->count;
        for (size_t j = i; j <= end; j++) {
          da_append(&curr_pattern, barcode->items[j]);
        }

        if (prev_pattern.count == 0) {
          prev_pattern = (IntDA){0};
          da_append_many(&prev_pattern, curr_pattern.items, curr_pattern.count);

          curr_pattern = (IntDA){0};
          continue;
        }

        bool breakOutOfCurrentWindow = false;
        for (size_t k = 0; k < curr_pattern.count; k++) {
          if (curr_pattern.items[k] != prev_pattern.items[k] &&
              (curr_pattern.items[k] != UNKNOWN &&
               prev_pattern.items[k] != UNKNOWN)) {
            breakOutOfCurrentWindow = true;
            break;
          }

          // We successfully reached the end of the barcode at this window len
          if ((i + k) == (barcode->count - 1)) {
            min_window_found = true;
          }
        }

        if (breakOutOfCurrentWindow || min_window_found) {
          break;
        }
        prev_pattern = (IntDA){0};
        da_append_many(&prev_pattern, curr_pattern.items, curr_pattern.count);

        curr_pattern = (IntDA){0};
      }

      if (min_window_found) {
        instruction_count = win_len;
        break;
      }
    }

    da_for_each(barcode, n) { printf("%d", *n); }
    printf("\n");

    if (instruction_count == -1) {
      printf("\tError Instruction count not found\n");
      return 1;
    }

    printf("\tinstruction_count: %d\n", instruction_count);

    total_instructions += instruction_count;
  }

  // Input: 3941 lines of max of 8 chars
  printf("Figure out the fewest number of instructions required to reprint "
         "each barcode in the list. What is the total number of required "
         "instructions?\n");
}
