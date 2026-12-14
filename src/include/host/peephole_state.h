#ifndef CCM1Q_PEEPHOLE_STATE_H
#define CCM1Q_PEEPHOLE_STATE_H

/* The last instruction accepted by the peephole matcher. */
enum PeepholeState {
  PEEPHOLE_IDLE = 0,
  PEEPHOLE_AFTER_WORD_MOVE = 1,
  PEEPHOLE_AFTER_MOVE_AND_INCREMENT = 2,
  PEEPHOLE_AFTER_TEST_OF_MOVE_DESTINATION = 3,
  PEEPHOLE_AFTER_WORD_DECREMENT = 4,
  PEEPHOLE_AFTER_COMPARE_OF_DECREMENT = 5,
  PEEPHOLE_AFTER_COMPARE_OF_INCREMENT = 6,
  PEEPHOLE_AFTER_MOVE_OF_DECREMENT = 7,
  PEEPHOLE_AFTER_INCREMENT_OF_MOVE_DESTINATION = 8,
  PEEPHOLE_AFTER_MOVE_TO_ADDRESS_REGISTER = 10,
  PEEPHOLE_AFTER_MOVE_FROM_ADDRESS_REGISTER = 11,
  PEEPHOLE_AFTER_LONG_REGISTER_MOVE = 20,
};

typedef struct PeepholeStage {
  char comments[512];
  char label[17];
} PeepholeStage;

_Static_assert(__builtin_offsetof(PeepholeStage, label) == 512, "peephole label position");

int peep_put_stage(PeepholeStage *stage, int newline_before, int newline_after);

void peep_reset(void);
int peep_abort_window(int newline_after_last);
int peep_put_label_field(const char *line);
void write_peephole_comment_byte(char character);

#endif
