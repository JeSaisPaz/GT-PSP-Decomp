/* GT PSP EBOOT 0x00265608 - leaf helper */
#include "r5_up21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"

void *r5_up21_00265608(void *source, GenObj_up21_arg1_4d9e03 *input)
{
  callee_00384f44(source, ((void *) GT_LOAD_P(void, input->f_14)) + 4);
  return source;
}
