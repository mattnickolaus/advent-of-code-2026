
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>

#define MUTIL_IMPLEMENTATION
#define MUTIL_STRIP_PREFIX
#include "mutil.h"

typedef struct {
  char **items;
  size_t capacity;
  size_t count;
} StringDA;

enum operationType { NONE, MULTIPLY, DIVIDE, REPLACE, OCTAL, BACKSPACE };

typedef struct {
  enum operationType operation;
  int a;
  int b;
} Button;

typedef struct {
  Button *items;
  size_t capacity;
  size_t count;
} IntDA;

void stripNewline(char *buffer) { buffer[strcspn(buffer, "\n")] = '\0'; }
void stripCarriageReturn(char *buffer) { buffer[strcspn(buffer, "\r")] = '\0'; }

void removeAllOccurencesCharInPlace(char *str, char toRemove) {
  char *read = str;
  char *write = str;

  // Goes through the chars and adds in place rewrite the char at the write
  // pointer if its not a whitespace char
  while (*read != '\0') {
    if (*read != toRemove) {
      *write = *read;
      write++;
    }
    read++;
  }
  *write = '\0';
}

#define BUFFER_SIZE_LIMIT 1024

bool readFileIntoArray(char *filePath, StringDA *inputValues) {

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

    // Get splits the string by delimintor and gets the next part
    for (char *token = strtok(str_val, " "); token != NULL;
         token = strtok(NULL, " ")) {
      removeAllOccurencesCharInPlace(token, '[');
      removeAllOccurencesCharInPlace(token, ']');

      da_append(inputValues, token);
    }
  }
  fclose(file);

  return true;
}

// #define INPUT_FILE_PATH "./day_5_1_input.txt"
#define INPUT_FILE_PATH "./day_5_1_sample_input.txt"

int main(void) {
  StringDA inputValues = {0};

  bool suc = readFileIntoArray(INPUT_FILE_PATH, &inputValues);
  if (!suc) {
    printf("Failed to read file\n");
    return 1;
  }

  printf("\nButtons:\n");
  da_for_each(&inputValues, button) { printf("'%s'\n", *button); }

  printf(
      "Considering just the buttons on the Elves' fancy microwave, what is the "
      "sum of every number reachable in at most three button presses?\n");

  printf("\tTotal Instruction Count:\n");
}
