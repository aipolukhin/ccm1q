#include "compiler_abi.h"
extern int report_stream_failure(void);
int check_output_stream(int stream)
{
  int result;

  result = stream;
  if ( (*(unsigned char *)(stream + 12) & 0x20) != 0 )
    return report_stream_failure();
  return result;
}
