/* GT PSP EBOOT 0x00386fe8 - leaf helper */
#include "gen_bulk2_33_p.h"

void gen_33_p_00386fe8(GenObj_33_p_arg0_cd63f9 *object, GenObj_33_p_arg1_ba9da9 *object2)
{
  u32 *handle;
  s32 state;
  u32 word;
  u32 *handle2;
  GenObj_33_p_arg1_ba9da9 *entry;
  handle = ((void *) object) + (-24);
  while (1)
  {
    entry = (void *) handle;
    state = gen_callee_0038672c(GT_LOAD_P(u16, object2->f_8), GT_LOAD_P(u16, object2->f_c), GT_LOAD_P(u16, entry->f_8), GT_LOAD_P(u16, entry->f_c));
    handle2 = ((void *) object) + 8;
    if (state == 0)
      break;
    word = entry->f_4;
    object->f_0 = entry->f_0;
    object->f_4 = word;
    handle = ((void *) entry) + (-24);
    object = (void *) entry;
    if (((void *) handle2) != (&entry->f_8))
    {
      gen_callee_00386d88(handle2, &entry->f_8);
    }
  }

  word = object2->f_4;
  object->f_0 = object2->f_0;
  object->f_4 = word;
  if (((void *) handle2) == (&object2->f_8))
  {
    return;
  }
  gen_callee2_00386d88(handle2, ((void *) object2) + 8);
  return;
}
