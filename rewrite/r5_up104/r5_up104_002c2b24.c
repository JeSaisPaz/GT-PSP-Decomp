/* GT PSP EBOOT 0x002c2b24 - leaf helper */
#include "r5_up104.h"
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

void r5_up104_002c2b24(void)
{
  s32 status;
  u32 outcome;
  GenObj_up104_002c2b24_ptr *node;
  s32 byte_position;
  byte_position = 0;
  node = (void *) gen_arru32_004fbd90;
  outcome = gen_data_004fbd90;
  while (1)
  {
    node->f_c = 0;
    byte_position = byte_position + 1;
    callee_00324c74(node->f_4);
    callee_1573db_0031799c(outcome);
    status = node->f_4;
    if (status != 0)
    {
      callee_00324be0(status);
      callee_00360654(status);
    }
    status = node->f_8;
    node = ((void *) node) + 0x1c;
    if (status != 0)
    {
      callee_00324be0(status);
      callee_00360654(status);
    }
    if (byte_position == 6)
      break;
    outcome = node->f_0;
  }

  outcome = callee_003276f4(gen_arru8_004fbd58);
  callee_00331254(outcome);
  return;
}
