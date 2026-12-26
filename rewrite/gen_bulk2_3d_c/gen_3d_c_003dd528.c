/* GT PSP EBOOT 0x003dd528 - leaf helper */
#include "gen_bulk2_3d_c.h"

GenObj_3d_c_arg0_519f33 *gen_3d_c_003dd528(GenObj_3d_c_arg0_519f33 *object, GenObj_3d_c_arg1_4c4904 *value2)
{
  u32 word;
  s32 offset;
  s32 state;
  GenObj_3d_c_003dd528_tmp4 *entry;
  entry = GT_LOAD_P(GenObj_3d_c_003dd528_tmp4, value2->f_24);
  GT_STORE_P(object->f_4 , entry);
  if (entry != 0)
  {
    do
    {
      offset = entry->f_4;
      if (offset == 0)
      {
        word = value2->f_20;
        goto label_1;
      }
      state = entry->f_4;
      if (offset == state)
      {
        entry->f_4 = offset + 1;
      }
    }
    while (state != offset);
  }
  word = value2->f_20;
  label_1:
  object->f_0 = word;

  return object;
}
