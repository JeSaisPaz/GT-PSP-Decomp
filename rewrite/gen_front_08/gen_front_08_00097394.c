/* GT PSP EBOOT 0x00097394 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_00097394(GenObj_front_08_arg0_72c24a *value, void *value2)
{
  GenObj_front_08_00097394_tmp *entry;
  u32 state;
  s32 offset;
  u32 offset2;
  u32 result;
  offset = 0;
  entry = ((void *) value) + 0x78;
  do
  {
    offset = offset + 1;
    entry->f_cc = 0xffffffff;
    entry->f_d0 = 0;
    entry->f_d1 = 0;
    entry = ((void *) entry) + 0xd4;
  }
  while (offset != 4);
  gen_callee_f2e3a7_000971fc(value, value2);
  result = 0;
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_00097394_1, value->f_58) != 0)
  {
    result = GT_LOAD_P(GenObj_front_08_GenObjNest_00097394_1, value->f_58)->f_10;
  }
  value = ((void *) value) + 0x70;
  offset2 = 0;
  do
  {
    gen_callee_219165_003529a0();
    gen_callee_ee28b2_00096b88(value2, offset2, result);
    gen_callee_fd801c_00095d84(value2, offset2);
    state = offset2 & 1;
    offset2 = offset2 + 1;
    if (state != 0)
    {
      gen_callee_6c7531_0035206c(180.0f);
    }
    gen_callee_7e56f7_003527f4(((void *) value) + 0x14);
    if (value->f_da != '\0')
    {
      gen_callee_8b0b1e_003522e0(1.0f, 1.0f, -1.0f);
    }
    gen_callee_7e56f7_003527f4(((void *) value) + 0x54);
    value = ((void *) value) + 0xd4;
    gen_callee_68b778_00352940();
  }
  while (offset2 != 4);
  return;
}
