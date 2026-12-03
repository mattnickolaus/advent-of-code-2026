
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

void stripNewline(char *buffer) { buffer[strcspn(buffer, "\n")] = '\0'; }
void stripCarriageReturn(char *buffer) { buffer[strcspn(buffer, "\r")] = '\0'; }

bool parseIntFromString(char *v, int *i) {
  char *endptr;
  long value = strtol(v, &endptr, 10);
  if (v == endptr && *endptr != '\0' && (value < INT_MIN || value > INT_MAX)) {
    printf("parseIntFromString: Error no valid int found - attempted to "
           "read:'%s'\n",
           v);
    return false;
  }
  *i = (int)value;

  return true;
}

#define BUFFER_SIZE_LIMIT 2048

bool readFileIntoString(char *filePath, char *buffer) {

  FILE *file = fopen(filePath, "r");
  if (file == NULL) {
    perror("Error opening data file\n");
    return false;
  }

  while (fgets(buffer, BUFFER_SIZE_LIMIT, file) != NULL) {
    stripNewline(buffer);
    stripCarriageReturn(buffer);
  }
  fclose(file);

  return true;
}

enum hashedROYGBV { RED, ORANGE, YELLOW, GREEN, BLUE, VIOLET };

int hashROYGBVInput(char c) {
  int hashed = -1;
  switch (c) {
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

bool convertInputToArray(char *buffer, IntDA *inputValues) {
  // Always starts with r
  da_append(inputValues, RED);

  int len = strlen(buffer);
  for (int i = 0; i < len; i++) {
    char c = buffer[i];

    int hashed = hashROYGBVInput(c);

    if (hashed == -1) {
      return false;
    }

    da_append(inputValues, hashed);
  }

  return true;
}

#define INPUT_FILE_PATH "./day_2_1_input.txt"

#define OPTIONS_LEN 6 // roygbv -> len of 6

int main(void) {
  IntDA inputValues = {0};

  char buffer[BUFFER_SIZE_LIMIT];

  bool suc = readFileIntoString(INPUT_FILE_PATH, buffer);
  if (!suc) {
    printf("Failed to read file\n");
    return 1;
  }

  suc = convertInputToArray(buffer, &inputValues);
  if (!suc) {
    printf("Failed to hash convert string input\n");
    return 1;
  }

  int bucket[OPTIONS_LEN] = {0};
  // use a bucket to count up the number of each roygbv
  // for the (count - 1) of the letter add a 6, but
  // at the transition to the new letter add 5
  //
  // (r_count - 1) * 6 + 5 + (o_count - 1) * 6 + 5 + ...

  long total_distance = 0;
  for (size_t i = 0; (i + 1) < inputValues.count; i++) {
    int start = inputValues.items[i];
    int end = inputValues.items[i + 1];

    int d = 0;
    if (start >= end) { // case where we wrap around
      d = (end - start) + OPTIONS_LEN;
    } else {
      d = end - start;
    }

    total_distance += d;
  }

  printf("Starting at a red waypoint, what distance would the program cause "
         "the robot to travel?\n");
  printf("\tInput:%s\n", buffer);
  printf("\tTotal Distance:%ld\n", total_distance);
}
