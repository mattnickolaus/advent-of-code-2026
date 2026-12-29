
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

enum operationType { NUMBER = 1, MULTIPLY, DIVIDE, REPLACE, OCTAL, BACKSPACE };

typedef struct {
  enum operationType operation;
  int a;
  int b;
  int hashedID;
} Button;

typedef struct {
  Button *items;
  size_t capacity;
  size_t count;
} ButtonDA;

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

void hashButton(Button *b) { b->hashedID = 33 * (b->a - b->b + b->operation); }

bool parseButton(char *s, ButtonDA *ba) {
  if (strcmp(s, "bksp") == 0) {
    Button button = {0};
    button.operation = BACKSPACE;
    hashButton(&button);

    da_append(ba, button);

  } else if (strcmp(s, "oct") == 0) {
    Button button = {0};
    button.operation = OCTAL;
    hashButton(&button);

    da_append(ba, button);
  } else if (strstr(s, "->")) {
    Button button = {0};
    button.operation = REPLACE;
    char *a_str = strtok(s, "->");
    if (!parseIntFromString(a_str, &button.a)) {
      return false;
    }

    char *b_str = strtok(NULL, "->");
    if (!parseIntFromString(b_str, &button.b)) {
      return false;
    }
    button.hashedID = 33 * (button.a - button.b + REPLACE);
    hashButton(&button);

    da_append(ba, button);

  } else if (strstr(s, "/")) {
    Button button = {0};
    button.operation = DIVIDE;

    // Move the "/#" pointer forward to ignore the '/'
    //            ^
    s++;
    if (!parseIntFromString(s, &button.a)) {
      return false;
    }

    hashButton(&button);
    da_append(ba, button);

  } else if (strstr(s, "*")) {
    Button button = {0};
    button.operation = MULTIPLY;

    // Move the "*#" pointer forward to ignore the '*'
    //            ^
    s++;

    if (!parseIntFromString(s, &button.a)) {
      return false;
    }

    hashButton(&button);
    da_append(ba, button);

  } else {
    Button button = {0};
    button.operation = NUMBER;

    bool suc = parseIntFromString(s, &button.a);
    if (!suc) {
      return false;
    }

    hashButton(&button);
    da_append(ba, button);
  }

  return true;
}

#define KVP_INIT_CAP 256

typedef struct {
  char *key;
  int value;
  bool occupied;
} KeyValue;

typedef struct {
  KeyValue *items;
  size_t count;
  size_t capacity;
} KeyValuePairs;

// Using prime 33 to muliply by the sum
uint32_t hash(uint8_t *buf, size_t buf_size) {
  uint32_t result = 0;
  for (size_t i = 0; i < buf_size; i++) {
    result = result * 33 + (uint32_t)buf[i];
  }

  return result;
}

#define hm_init(ht, cap)                                                       \
  do {                                                                         \
    (ht)->items = malloc(sizeof(*(ht)->items) * cap);                          \
    memset((ht)->items, 0, sizeof(*(ht)->items) * cap);                        \
    (ht)->count = 0;                                                           \
    (ht)->capacity = (cap);                                                    \
  } while (0)

bool hm_set(KeyValuePairs *kvp, KeyValue item) {
  size_t expected_capacity = kvp->count + 1;
  if (kvp->capacity == 0) {
    hm_init(kvp, KVP_INIT_CAP);

  } else if (expected_capacity > kvp->capacity) {
    size_t old_capacity = kvp->capacity;
    KeyValue old_copy[kvp->capacity + 1];
    memcpy(old_copy, kvp->items, kvp->capacity * sizeof(*kvp->items));

    while (expected_capacity > kvp->capacity) {
      kvp->capacity *= 2;
    }
    free(kvp->items);
    kvp->items = malloc(kvp->capacity * sizeof(*kvp->items));
    memset(kvp->items, 0, kvp->capacity * sizeof(*kvp->items));
    kvp->count = 0;

    // recalculates and inserts all previous hashes
    for (int i = 0; i < old_capacity; i++) {
      hm_set(kvp, old_copy[i]);
    }
  }

  uint32_t h = hash((uint8_t *)item.key, strlen(item.key)) % kvp->capacity;
  // Keep looping until a space is not occupied and the key is not equal
  for (size_t i = 0; i < kvp->capacity && kvp->items[h].occupied &&
                     strcmp(kvp->items[h].key, item.key) != 0;
       i++) {
    h = (h + 1) % kvp->capacity;
  }

  if (kvp->items[h].occupied) {
    if (strcmp(kvp->items[h].key, item.key) != 0) {
      printf("[ERROR] Table Overflow");
      return false;
    }

    // just updating the value
    kvp->items[h].value = item.value;
  } else {
    // inserting new value
    kvp->items[h] = item;
    kvp->items[h].occupied = true;
    kvp->count++;
  }

  return true;
}

KeyValue *hm_get(KeyValuePairs *kvp, char *key) {
  if (key && key[0] == '\0') {
    printf("Please provide a key\n");
    return NULL;
  }

  uint32_t h = hash((uint8_t *)key, strlen(key)) % kvp->capacity;

  // Keep looping until a the key is equal or we exceeded capacity
  for (size_t i = 0;
       i < kvp->capacity &&
       strcmp(kvp->items[h].key != NULL ? kvp->items[h].key : "", key) != 0;
       i++) {
    h = (h + 1) % kvp->capacity;
  }

  if (strcmp(kvp->items[h].key != NULL ? kvp->items[h].key : "", key) != 0) {
    printf("Could not find value from key\n");
    return NULL;
  }
  return &kvp->items[h];
}

int hm_pop(KeyValuePairs *kvp, char *key) {
  KeyValue *to_be_removed = hm_get(kvp, key);
  if (to_be_removed == NULL) {
    return 0;
  }

  int popped_value = to_be_removed->value;
  memset(to_be_removed, 0, sizeof(KeyValue));

  kvp->count--;
  return popped_value;
}

bool hm_contains(KeyValuePairs *kvp, char *key) {
  if (key && key[0] == '\0') {
    printf("Please provide a key\n");
    return false;
  }

  uint32_t h = hash((uint8_t *)key, strlen(key)) % kvp->capacity;

  // Keep looping until a the key is equal or we exceeded capacity
  for (size_t i = 0;
       i < kvp->capacity &&
       strcmp(kvp->items[h].key != NULL ? kvp->items[h].key : "", key) != 0;
       i++) {
    h = (h + 1) % kvp->capacity;
  }

  if (strcmp(kvp->items[h].key != NULL ? kvp->items[h].key : "", key) != 0) {
    return false;
  }
  return true;
}

size_t hm_length(KeyValuePairs *kvp) { return kvp->count; }

/*** Messing with arenas for allocation of the Keys in the loop ***/

typedef struct {
  unsigned char *buf;
  size_t buf_len;
  size_t offset;
} KeysArena;

void *arena_alloc_align(KeysArena *ka, size_t size, size_t align) {
  // Algin offset
  uintptr_t cur_ptr = (uintptr_t)ka->buf + (uintptr_t)ka->offset;
  uintptr_t offset = align_forward(cur_ptr, align);
  offset -= (uintptr_t)ka->buf;

  if (offset + size <= ka->buf_len) {
    void *ptr = &ka->buf[offset];
    ka->offset = offset + size;

    memset(ptr, 0, size);
    return ptr;
  }
  printf("Could not allocate memory for new key, ran out of memory");
  return NULL;
}

#ifndef DEFAULT_ALIGNMENT
#define DEFAULT_ALIGNMENT (2 * sizeof(void *))
#endif

// Because C doesn't have default parameters
void *arena_alloc(KeysArena *ka, size_t size) {
  return arena_alloc_align(ka, size, DEFAULT_ALIGNMENT);
}

void arena_init(KeysArena *ka, void *backing_buffer,
                size_t backing_buffer_length) {
  ka->buf = (unsigned char *)backing_buffer;
  ka->buf_len = backing_buffer_length;
  ka->offset = 0;
}

void arena_free_all(KeysArena *ka) { ka->offset = 0; }

// #define INPUT_FILE_PATH "./day_5_1_input.txt"
#define INPUT_FILE_PATH "./day_5_1_sample_input.txt"

int main(void) {
  StringDA inputValues = {0};

  bool suc = readFileIntoArray(INPUT_FILE_PATH, &inputValues);
  if (!suc) {
    printf("Failed to read file\n");
    return 1;
  }

  ButtonDA ba = {0};

  printf("\nButtons:\n");
  da_for_each(&inputValues, buttonStr) {

    bool suc = parseButton(*buttonStr, &ba);
    if (!suc) {
      printf("Unable to parse Button:'%s'\n\t", *buttonStr);
      return 1;
    }
  }

  da_for_each(&ba, button) {
    if (button->operation == NUMBER) {
      // add all the combinations of buttons
    }
  }

  printf(
      "Considering just the buttons on the Elves' fancy microwave, what is the "
      "sum of every number reachable in at most three button presses?\n");

  printf("\tTotal Instruction Count:\n");
}
