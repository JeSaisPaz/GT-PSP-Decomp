/* GT PSP EBOOT 0x003fa8d8 - leaf helper */
#include "gen_bulk2_3d_l.h"

void *gen_3d_l_003fa8d8(GenObj_3d_l_arg0_6b281a *value, u32 *object2)
{
  void *handle;
  GenObj_3d_l_003fa8d8_tmp2 *entry;
  void *handle2;
  GenObj_3d_l_003fa8d8_tmp4 *entry2;
  handle2 = ((void *) value) + 4;
  entry2 = handle2;
  if (GT_LOAD_P(GenObj_3d_l_003fa8d8_tmp2, value->f_8) != 0)
  {
    entry = GT_LOAD_P(GenObj_3d_l_003fa8d8_tmp2, value->f_8);
    do
    {
      if (entry->f_10 < (*object2))
      {
        handle = GT_LOAD_P(void, entry->f_c);
      }
      else
      {
        handle = GT_LOAD_P(void, entry->f_8);
        entry2 = (void *) entry;
      }
      entry = handle;
    }
    while (handle != 0);
  }
  if ((entry2 != handle2) && (entry2->f_10 <= (*object2)))
  {
    handle2 = entry2;
  }
  return handle2;
}
