/* GT PSP EBOOT 0x00327828 - leaf helper */
#include "gen_bulk2_2c_q.h"

void gen_2c_q_00327828(GenObj_2c_q_arg0_cf96df *object, u8 *object2)
{
  u8 *handle;
  s32 index;
  u32 offset;
  GenObj_2c_q_00327828_ptr2 *entry;
  if ((object->f_18 + object->f_14) != 0)
  {
    offset = 0;
    handle = object2;
    do
    {
      *handle = 0;
      offset = offset + 1;
      handle = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) object2)))))))))))) + offset;
    }
    while (offset < ((u32) (object->f_14 + object->f_18)));
  }
  for (entry = GT_LOAD_P(GenObj_2c_q_00327828_ptr2, object->f_10); entry != 0; entry = GT_LOAD_P(GenObj_2c_q_00327828_ptr2, entry->f_0))
  {
    index = GT_LOAD_FN(GenVfn_00327828_1, GT_LOAD_P(GenVt_00327828_object, object->f_0)->f_10)(object, entry);
    object2[index] = 1;
  }

  return;
}
