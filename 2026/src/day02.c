#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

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
  return -1;
}

int move(char current, char dest) {
  int start = instr_pos(current);
  int arrive = instr_pos(dest);
  if (start < 0 || arrive < 0) {
    return -1;
  }

  int movement = 0;
  if (start < arrive) {
    movement = arrive - start;
  } else if (start == arrive) {
    movement = 6;
  } else {
    movement = 6 - start + arrive;
  }
  return movement;
}

void advance_pos(char instruction, Waypoint *waypoint) {
  int movement = move(waypoint->instruction, instruction);
  if (movement < 0) {
    exit(EXIT_FAILURE);
  }

  waypoint->instruction = instruction;
  waypoint->position += movement;
}

int main() {
  char *instructions = read_file("../inputs/2026/day02.txt", NULL);
  if (!instructions) {
    return 1;
  }

  Waypoint waypoint = (Waypoint){.instruction = 'r', .position = 0};

  char instr;
  size_t count = 0;
  while ((instr = instructions[count++]) != '\0') {
    if (isspace((unsigned char)instr))
      continue;
    advance_pos(instr, &waypoint);
  }
  printf("Traveled distance: %d", waypoint.position);
  free(instructions);
  return 0;
}
