/* GT PSP EBOOT 0x0008131c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008131c(GenObj_front_08_arg0_72d743 *value)
{
  GenObj_front_08_0008131c_ptr *entry;
  s32 state;
  GenObj_front_08_0008131c_tmp2 *entry2;
  u32 result;
  u32 offset;
  GenObj_front_08_0008131c_tmp5 *entry3;
  if ((((value->f_40 != 0) && ((*((s32 *) (((void *) GT_LOAD_P(u8, value->f_188)) + (-0xc)))) != 0)) && ((entry2 = gen_callee_a024e5_002f4c54(value->f_40, 500), entry2 != 0))) && ((offset = 0, entry2->f_6 != 0)))
  {
    result = entry2->f_8;
    entry3 = (void *) entry2;
    while (1)
    {
      offset = offset + 1;
      entry = gen_callee_a024e5_002f4c54(value->f_40_u32, result);
      if ((entry != 0) && ((state = gen_callee_02250e_003778c4(GT_LOAD_P(u8, entry->f_0), GT_LOAD_P(u8, value->f_188)), state == 0)))
        break;
      if (((u32) ((s32) entry2->f_6)) <= offset)
      {
        return;
      }
      result = entry3->f_c;
      entry3 = ((void *) entry3) + 4;
    }

    GT_STORE_P(value->f_18c_ptr1 , entry);
  }
  return;
}
