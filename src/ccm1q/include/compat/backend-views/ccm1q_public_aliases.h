/* Underlying types queried from compiler record definitions.
 * See ../public-types-v2.json: jmp_buf int[16], wctype_t unsigned16,
 * LPDWORD -> DWORD, PINPUT_RECORD -> existing _INPUT_RECORD (20 bytes). */
typedef int jmp_buf[16];
typedef unsigned short wctype_t;
typedef DWORD *LPDWORD;
typedef _INPUT_RECORD *PINPUT_RECORD;
typedef char ccm1q_jmp_buf_size[(sizeof(jmp_buf)==64)?1:-1];
typedef char ccm1q_wctype_size[(sizeof(wctype_t)==2)?1:-1];
typedef char ccm1q_input_record_size[(sizeof(_INPUT_RECORD)==20)?1:-1];
#define alloca __builtin_alloca
