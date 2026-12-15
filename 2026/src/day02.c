#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "utils.h"

#define INSTRUCTION_SET "roygbv"
#define INSTRUCTION_NUM 6

typedef struct _Waypoint {
  char instruction;
  int position;
} Waypoint;

int instr_pos(char instruction) {
  for (int i = 0; i < INSTRUCTION_NUM; i++) {
    if (INSTRUCTION_SET[i] == instruction) {
      return i + 1;
    }
  }
  fprintf(stderr, "Unknown instruction: %c", instruction);
  exit(EXIT_FAILURE);
}

int move(char current, char dest) {
  int start = instr_pos(current);
  int arrive = instr_pos(dest);

  int q = start < arrive ? 0 : 6;
  return arrive - start + q;
}

void advance_pos(char instruction, Waypoint *waypoint) {
  int movement = move(waypoint->instruction, instruction);

  waypoint->instruction = instruction;
  waypoint->position += movement;
}

void count_instructions(char *instructions, int *counted) {
  for (const char *p = instructions; *p != '\0'; p++) {
    if (*p >= 'a' && *p <= 'z')
      counted[*p - 'a']++;
  }
}

void part2(char *instructions) {
  int counted[26] = {0};
  count_instructions(instructions, counted);

  int cumul = 0;

  for (int i = 0; i > -INSTRUCTION_NUM; i--) {
    int access = i >= 0 ? i : INSTRUCTION_NUM + i;
    char instr = INSTRUCTION_SET[access];
    int count = counted[instr - 'a'];
    memset(instructions + cumul, instr, count);
    cumul += count;
  }
}

int main() {
  char *instructions = read_file("./inputs/day02.txt", NULL);
  if (!instructions) {
    return 1;
  }
  part2(instructions);

  Waypoint waypoint = (Waypoint){.instruction = 'r', .position = 0};

  for (const char *p = instructions; *p != '\0'; p++) {
    if (isspace((unsigned char)*p))
      continue;
    advance_pos(*p, &waypoint);
  }
  printf("Traveled distance: %d\n", waypoint.position);
  free(instructions);
  return 0;
}
