/* GT PSP EBOOT 0x00427d64 - leaf helper */
#include "r8u_t16.h"

void r8u_t16_00427d64(GenObj_t16_arg0_ce2e99 *value, void *value2, void *value3)
{
  GenFrame_00427d64 frame;
  GenObj_t16_00427d64_tmp *entry;
  s32 state;
  u32 *handle;
  void *handle2;
  if ((GT_LOAD_P(void, value->f_c) == value2) && ((handle2 = ((void *) value) + 4, value3 == handle2)))
  {
    gen_callee_00427a70(value, value->f_8);
    GT_STORE_P(value->f_10 , handle2);
    value->f_14_u32 = 0;
    GT_STORE_P(value->f_c , handle2);
    value->f_8 = 0;
  }
  else
    if (value3 != value2)
  {
    do
    {
      handle2 = gen_callee_0035b100(value2);
      entry = gen_callee_0035b444(value2, ((void *) value) + 4);
      handle = GT_LOAD_P(void, entry->f_1c) + (-0xc);
      if ((handle != gen_arru32_00570fd0) && ((state = gen_callee_0035c804(GT_LOAD_P(void, entry->f_1c) + (-4), 0xffffffff), state < 1)))
      {
        gen_callee_0038142c(handle, frame.f_40);
      }
      gen_callee_00265d68(((void *) entry) + 0x10);
      gen_callee_00331254(entry, 0x24, 4);
      value->f_14 = value->f_14 + (-1);
      value2 = handle2;
    }
    while (value3 != handle2);
  }
  return;
}
