/* GT PSP EBOOT 0x0005b550 - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_04_0005b550(GenObj_front_04_arg0_b6a256 *object)
{
  s8 state;
  GenObj_front_04_0005b550_tmp *entry;
  s32 offset;
  GenObj_front_04_0005b550_tmp3 *entry2;
  entry = GT_LOAD_P(GenObj_front_04_0005b550_tmp, object->f_0);
  if (entry->f_3fdb != '\0')
  {
    gen_callee_6b2709_0005b46c(object);
    entry = GT_LOAD_P(GenObj_front_04_0005b550_tmp, object->f_0);
  }
  GT_LOAD_P(GenObj_front_04_GenObjNest_0005b550_1, entry->f_5b8)->f_34 = 0;
  GT_LOAD_P(GenObj_front_04_0005b550_tmp, object->f_0)->f_3fd4 = 0;
  entry = GT_LOAD_P(GenObj_front_04_0005b550_tmp, object->f_0);
  entry2 = GT_LOAD_P(GenObj_front_04_0005b550_tmp3, entry->f_5ac);
  offset = 0;
  if (((u8) entry2->f_26) == '\0')
  {
    return;
  }
  while (1)
  {
    entry = ((void *) (((void *) entry) + (offset * 0x18))) + 0x3e90;
    entry->f_9_u8 = 0xff;
    if (entry->f_8 == (-1))
    {
      entry->f_a = entry->f_a + 1;
    }
    else
    {
      entry->f_12 = entry->f_12 + 1;
      state = gen_callee_5e0f2d_000d7118(entry2, (s32) entry->f_8);
      entry->f_9 = state;
      if (state == '\0')
      {
        entry->f_10 = entry->f_10 + 1;
      }
    }
    offset = offset + 1;
    if (offset == 8)
      break;
    entry = GT_LOAD_P(GenObj_front_04_0005b550_tmp, object->f_0);
  }

  gen_callee_610ca9_fixe2f574_000d0d24(GT_LOAD_P(GenObj_front_04_GenObjNest_0005b550_3, GT_LOAD_P(GenObj_front_04_0005b550_tmp, object->f_0)->f_3f50)->f_7c);
  return;
}
