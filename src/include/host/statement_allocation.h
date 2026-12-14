#ifndef CCM1Q_STATEMENT_ALLOCATION_H
#define CCM1Q_STATEMENT_ALLOCATION_H

enum { STATEMENT_ALLOCATIONS_PER_CHUNK = 112 };

enum SdsStatementAllocationMark {
  STATEMENT_IN_LIVE_RANGE = 1,
  STATEMENT_STARTS_LIVE_RANGE = 2,
  STATEMENT_ENDS_LIVE_RANGE = 4,
};

typedef struct SdsStatementAllocation {
  int frame_offset;
  unsigned int registers;
} SdsStatementAllocation;

typedef struct SdsStatementAllocationChunk {
  struct SdsStatementAllocationChunk *next;
  unsigned short count;
  unsigned char lifetime_marks[STATEMENT_ALLOCATIONS_PER_CHUNK];
  SdsStatementAllocation entries[STATEMENT_ALLOCATIONS_PER_CHUNK];
} SdsStatementAllocationChunk;

_Static_assert(__builtin_offsetof(SdsStatementAllocationChunk, entries) == 120,
               "statement allocation entries follow the lifetime marks");
_Static_assert(sizeof(SdsStatementAllocationChunk) == 1016,
               "statement allocation chunk size");

struct SdsSourceStatement;

extern SdsStatementAllocationChunk *statement_allocation_chunks;

SdsStatementAllocationChunk **allocate_statement_allocation_chunk(
    SdsStatementAllocationChunk **slot);
long long read_statement_allocation(const struct SdsSourceStatement *statement);
long long read_unmasked_statement_allocation(const struct SdsSourceStatement *statement);
unsigned int update_statement_allocation(const struct SdsSourceStatement *statement,
                                         int frame_offset, unsigned int registers);
unsigned int record_statement_home(const struct SdsSourceStatement *statement,
                                   int location_kind, int location_index);
int copy_statement_allocation(struct SdsSourceStatement *destination,
                              const struct SdsSourceStatement *source);

static inline SdsStatementAllocationChunk *statement_allocation_chunk_at(unsigned int *index)
{
  SdsStatementAllocationChunk *chunk = statement_allocation_chunks;
  while (chunk && *index >= chunk->count) {
    *index -= chunk->count;
    chunk = chunk->next;
  }
  return chunk;
}

static inline long long pack_statement_allocation(int frame_offset, unsigned int registers)
{
  return (long long)(((unsigned long long)registers << 32) | (unsigned int)frame_offset);
}

static inline unsigned int statement_allocation_registers(long long allocation)
{
  return (unsigned int)((unsigned long long)allocation >> 32);
}

typedef struct SdsSavedStackPop {
  struct SdsSavedStackPop *previous;
  int byte_count;
  int region_begin;
  int region_end;
} SdsSavedStackPop;

_Static_assert(sizeof(SdsSavedStackPop) == 16, "saved stack-pop pool entry");

SdsSavedStackPop *allocate_saved_stack_pop(void);

void set_stack_pop_drop_limit(int limit);

#endif
