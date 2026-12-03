#include <stdio.h>
#include <stdlib.h>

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

  int movement = 0;
  if (start < arrive) {
    movement = arrive - start;
  } else if (start == arrive) {
    movement = 6;
  } else {
    movement = 6 - start;
  }
  return movement;
}

void create_waypoint(Waypoint *waypoint) {
  waypoint = malloc(sizeof(Waypoint));
  if (waypoint == NULL) {
    perror("malloc");
    exit(EXIT_FAILURE);
  }
  waypoint->position = 0;
  waypoint->instruction = 'r';
}

void advance_pos(char instruction, Waypoint *waypoint) {
  if (waypoint == NULL) {
    create_waypoint(waypoint);
  }
  int movement = move(instruction, waypoint->instruction);

  waypoint->instruction = instruction;
  waypoint->position += movement;
}

int main() {}
