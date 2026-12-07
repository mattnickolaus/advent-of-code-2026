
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
  bool *items;
  size_t capacity;
  size_t count;
} BoolDA;

typedef struct {
  BoolDA *items;
  size_t capacity;
  size_t count;
} TwoDBoolArray;

void stripNewline(char *buffer) { buffer[strcspn(buffer, "\n")] = '\0'; }
void stripCarriageReturn(char *buffer) { buffer[strcspn(buffer, "\r")] = '\0'; }

bool parseBoolArrayFromString(char *v, BoolDA *ba) {
  int len = strlen(v);
  if (len == 0) {
    printf("String passed to parseBoolArrayFromString is empty: '%s'", v);
    return false;
  }

  for (int i = 0; i < len; i++) {
    char c = v[i];
    da_append(ba, c == '#');
  }

  return true;
}

#define BUFFER_SIZE_LIMIT 1024

bool readFileIntoArray(char *filePath, TwoDBoolArray *inputValues) {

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

    BoolDA ba = {0};
    bool suc = parseBoolArrayFromString(str_val, &ba);
    if (!suc) {
      return false;
    }

    da_append(inputValues, ba);
  }
  fclose(file);

  return true;
}

#define INPUT_FILE_PATH "./day_3_1_input.txt"
// #define INPUT_FILE_PATH "./day_3_1_sample_input.txt"

int main(void) {
  TwoDBoolArray inputValues = {0};

  bool suc = readFileIntoArray(INPUT_FILE_PATH, &inputValues);
  if (!suc) {
    printf("Failed to read file\n");
    return 1;
  }

  int cubeCounter = 0;

  for (size_t cubeSize = 2; (cubeSize - 1) < inputValues.count; cubeSize++) {

    for (size_t i = 0; (i + (cubeSize - 1)) < inputValues.count; i++) {
      for (size_t j = 0; (j + (cubeSize - 1)) < inputValues.items[i].count;
           j++) {
        bool isAxisAlignedCube =
            (inputValues.items[i].items[j] &&                  // top left
             inputValues.items[i].items[j + (cubeSize - 1)] && // top right
             inputValues.items[i + (cubeSize - 1)].items[j] && // bottom left
             inputValues.items[i + (cubeSize - 1)]
                 .items[j + (cubeSize - 1)]); // bottom right

        if (isAxisAlignedCube) {
          cubeCounter++;
        }
      }
    }
  }

  //   #
  //  a|
  //    ----- #   <- top-right
  //      b
  //
  //
  //
  // #
  // ^
  // |      #  <- bottom-right
  // |
  // bottom-left

  // __asm__("int3");

  // Checking for valid rotated cubes
  for (size_t i = 0; i < inputValues.count; i++) {
    for (size_t j = 0; j < inputValues.items[i].count; j++) {

      if (!inputValues.items[i].items[j]) {
        continue;
      }

      size_t max_a = (inputValues.count - i);
      size_t max_b = inputValues.items[i].count - (j > i ? j : i);
      if (max_a > j) {
        max_a = j + 1;
      }

      for (size_t a = 1; a < max_a; a++) {
        for (size_t b = 1; b < max_b; b++) {
          // Logic here is to try and get out as early as possible
          if (!inputValues.items[i + a].items[j + b]) {
            // top-right
            continue;
          }
          if ((j - a) < 0) {
            continue;
          }
          if (!inputValues.items[i + b].items[j - a]) {
            // bottom-left
            continue;
          }

          if (i + (a + b) >= inputValues.count ||
              j + (b - a) >= inputValues.items[i + (a + b)].count) {
            continue;
          }
          if (!inputValues.items[i + (a + b)].items[j + (b - a)]) {
            // bottom-right
            continue;
          }

          cubeCounter++;
        }
      }
    }
  }

  // Input is 141 x 141
  printf("Analyze your map again. Allowing for rotated squares, how many "
         "squares does the map contain?\n");
  printf("\tNumber of cubes: %d\n", cubeCounter);
}
