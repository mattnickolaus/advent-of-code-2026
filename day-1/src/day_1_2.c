
#include <limits.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>

#define MUTIL_IMPLEMENTATION
#define MUTIL_STRIP_PREFIX
#include "mutil.h"

typedef struct {
  int priority;
  int value;
} HeapNode;

typedef struct {
  HeapNode *items;
  size_t count;
  size_t capacity;
} MinHeap;

void bubble_up(MinHeap *mh, int index) {
  if (index == 0) {
    return;
  }
  int parent_index = (index - 1) / 2; // Should truncate the value
  if (mh->items[parent_index].priority > mh->items[index].priority) {
    HeapNode temp = mh->items[parent_index];
    mh->items[parent_index] = mh->items[index];
    mh->items[index] = temp;
    bubble_up(mh, parent_index);
  }
}

void mh_push(MinHeap *mh, HeapNode n) {
  da_append(mh, n);
  bubble_up(mh, mh->count - 1);
}

void bubble_down(MinHeap *mh, size_t index) {
  size_t left_child_index = 2 * index + 1;
  size_t right_child_index = 2 * index + 2;
  size_t max_index = index;

  if (left_child_index < mh->count &&
      mh->items[left_child_index].priority < mh->items[max_index].priority) {
    max_index = left_child_index;
  }

  if (right_child_index < mh->count &&
      mh->items[right_child_index].priority < mh->items[max_index].priority) {
    max_index = right_child_index;
  }

  if (max_index != index) {
    HeapNode temp = mh->items[index];
    mh->items[index] = mh->items[max_index];
    mh->items[max_index] = temp;

    bubble_down(mh, max_index);
  }
}

HeapNode mh_specific_da_pop(MinHeap *mh, size_t i) {
  if (mh->count == 0) {
    printf("Error: no items in array to pop");
    return (HeapNode){0};
  }
  if (i >= mh->count) {
    printf("Error: index:%zu is out of bounds of array", i);
    return (HeapNode){0};
  }
  HeapNode popped_item = mh->items[i];

  for (; i < mh->count - 1; i++) {
    mh->items[i] = mh->items[i + 1];
  }
  mh->items[i] = (HeapNode){0};

  mh->count--;
  return popped_item;
}

HeapNode mh_pop(MinHeap *mh) {
  if (mh->count == 0) {
    return (HeapNode){0};
  }
  if (mh->count == 1) {
    return mh_specific_da_pop(mh, 0);
  }

  HeapNode root = mh->items[0];
  mh->items[0] = mh_specific_da_pop(mh, mh->count - 1);
  bubble_down(mh, 0);

  return root;
}

int mh_peek(MinHeap *mh) {
  if (mh->count == 0) {
    return 0;
  }
  return mh->items[0].value;
}

void mh_print(MinHeap *mh) {
  const char *root_vals = "                    %d        \n";
  const char *root_cons = "              /          \\  \n";
  const char *level_one = "             %d           %d   \n";
  const char *l_one_con = "           /  \\       /   \\ \n";
  const char *level_two = "          %d    %d     %d    %d \n";
  const char *l_two_con = "         / \\  / \\   / \\   / \\  \n";
  const char *lev_three = "        %d %d %d   %d  %d  %d %d  %d\n";

  for (size_t i = 0; i < (mh->count); i++) {
    if (i == 0) {
      printf(root_vals, mh->items[i].value);
    }
    if (i == 1) {
      printf("%s", root_cons);
      printf(level_one, mh->items[i].value, mh->items[i + 1].value);
    }
    if (i == 3) {
      printf("%s", l_one_con);
      printf(level_two, mh->items[i].value, mh->items[i + 1].value,
             mh->items[i + 2].value, mh->items[i + 3].value);
    }
    if (i == 7) {
      printf("%s", l_two_con);
      printf(lev_three, mh->items[i].value, mh->items[i + 1].value,
             mh->items[i + 2].value, mh->items[i + 3].value,
             mh->items[i + 4].value, mh->items[i + 5].value,
             mh->items[i + 6].value, mh->items[i + 7].value);
    }
  }
}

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

#define BUFFER_SIZE_LIMIT 1024

bool readFileIntoArray(char *filePath, IntDA *inputValues) {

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

    int value = 0;
    bool suc = parseIntFromString(str_val, &value);
    if (!suc) {
      return false;
    }

    da_append(inputValues, value);
  }
  fclose(file);

  return true;
}

#define INPUT_FILE_PATH "./day_1_input.txt"
// #define INPUT_FILE_PATH "./day_1_1_sample_input.txt"

#define BUCKET_SIZE 1000
// #define BUCKET_SIZE 100

int main(void) {
  IntDA inputValues = {0};

  bool suc = readFileIntoArray(INPUT_FILE_PATH, &inputValues);
  if (!suc) {
    printf("Failed to read file\n");
    return 1;
  }

  /*
   * The IDs are a max 3 digits so I'll just create a buffer with a length of
   * 1000 and then just use the value as the index as to count the three most
   * used values
   * */
  int bucket[BUCKET_SIZE] = {0};

  da_for_each(&inputValues, val) {
    if (*val > BUCKET_SIZE) {
      printf("Value is larger than set bucket size: %d", BUCKET_SIZE);
      return 1;
    }
    bucket[*val] += 1;
  }

  MinHeap mh = {0};

  for (int i = 0; i < ARRAY_LEN(bucket); i++) {
    if (bucket[i] == 0) {
      continue;
    }
    mh_push(&mh, (HeapNode){.priority = bucket[i], .value = i});
  }

  mh_print(&mh); // Prints top 5 of the heap

  HeapNode least = mh_pop(&mh);
  HeapNode second_least = mh_pop(&mh);
  HeapNode third_least = mh_pop(&mh);

  int answer = least.value * second_least.value * third_least.value;

  printf("Analyze your list of IDs again. What do you get if you multiply "
         "together the three IDs which appear least often?\n");
  printf("\nLowest three IDs: %d * %d * %d\n", least.value, second_least.value,
         third_least.value);

  printf("\tAnswer: %d\n", answer);
}
