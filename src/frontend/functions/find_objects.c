#include "compiler_abi.h"
#include "options_file.h"
extern int __cdecl find_obj_an(int, int);
extern int dump_source_objects(void);
int __cdecl find_objects(unsigned int *first_block_words);

int __cdecl find_objects(unsigned int *first_block_words)
{
  SdsSourceStatement *statement;
  int statement_cost;
  SdsSourceFlowBlock *block;
  int largest_cost;

  largest_cost = 32;
  for ( block = (SdsSourceFlowBlock *)first_block_words; block; block = block->next )
  {
    for ( statement = block->first_statement; statement; statement = statement->next )
    {
      statement_cost = find_obj_an((int)block, (int)statement->action_or_context);
      if ( largest_cost < statement_cost )
        largest_cost = statement_cost;
    }
  }
  if ( compiler_options.dump_function_passes )
    dump_source_objects();
  return largest_cost;
}
