/* GT PSP EBOOT 0x002c4af4 - leaf helper */
#include "r5_up106.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

u32 r5_up106_002c4af4(u32 source, u32 input)
{
  u32 status;
  u32 outcome;
  (void) source;
  outcome = 1;
  status = (input & 0xffff) >> 10;
  if ((input & 0x3ff) == 1)
  {
    GT_STORE_P(gen_ptr_004dba84 , gen_code_002c4898);
    outcome = 0;
  }
  else
    if ((input & 0x3ff) == 2)
  {
    if (status == 0)
    {
      GT_STORE_P(gen_ptr_004dba84 , gen_code_002c48a0);
      outcome = 1;
    }
    else
      if (status == 1)
    {
      GT_STORE_P(gen_ptr_004dba84 , gen_code_002c48f4);
      outcome = 1;
    }
    else
    {
      outcome = 1;
    }
  }
  gen_data_004fbf94 = input;
  return callee_002d57d8(outcome);
}
