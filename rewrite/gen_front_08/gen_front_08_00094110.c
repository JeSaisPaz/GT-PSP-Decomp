/* GT PSP EBOOT 0x00094110 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00094110(GenObj_front_08_arg0_e02e95 *object, GenObj_front_08_arg1_89d793 *object2)
{
  s32 state;
  u32 word;
  s8 state2;
  u32 state3;
  GenObj_front_08_00094110_tmp4 *entry;
  GenObj_front_08_00094110_tmp5 *entry2;
  entry = GT_LOAD_P(GenObj_front_08_00094110_tmp4, object->f_0);
  entry2 = GT_LOAD_P(GenObj_front_08_00094110_tmp5, object2->f_0);
  state = gen_callee_83d661_00332170(entry, entry2, 0x8c);
  if ((state == 0) && ((state = gen_callee_644496_00332170(((void *) entry) + 0x8c, ((void *) entry2) + 0x8c, 0x10), state == 0)))
  {
    word = entry2->f_9c;
    state3 = entry->f_9c;
    state3 = (((state3 << 0x18) | (((state3 >> 8) & 0xff) << 0x10)) | (((state3 >> 0x10) & 0xff) << 8)) | (state3 >> 0x18);
    if (state3 != ((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)))
    {
      return 0;
    }
    if ((state3 == 0) && ((word = entry->f_a4, ((((word & 0xff) != 0) || (((word >> 8) & 0xff) != 0)) || (((word >> 0x10) & 0xff) != 0)) || ((word >> 0x18) != 0))))
    {
      state2 = entry->f_b0;
    }
    else
    {
      state = gen_callee_644496_00332170(((void *) entry) + 0xa0, ((void *) entry2) + 0xa0, 0x10);
      if (state != 0)
      {
        return 0;
      }
      state2 = entry->f_b0;
    }
    if ((state2 == entry2->f_b0) && (entry->f_b1 == entry2->f_b1))
    {
      return 1;
    }
  }
  return 0;
}
