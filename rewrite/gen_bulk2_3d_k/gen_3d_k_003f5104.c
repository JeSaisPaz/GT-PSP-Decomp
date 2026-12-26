/* GT PSP EBOOT 0x003f5104 - leaf helper */
#include "gen_bulk2_3d_k.h"

void *gen_3d_k_003f5104(GenObj_3d_k_arg0_e0238e *value, u32 *object2)
{
  void *handle;
  GenObj_3d_k_003f5104_tmp2 *entry;
  void *handle2;
  handle2 = ((void *) value) + 4;
  if (GT_LOAD_P(GenObj_3d_k_003f5104_tmp2, value->f_8) != 0)
  {
    entry = GT_LOAD_P(GenObj_3d_k_003f5104_tmp2, value->f_8);
    do
    {
      if (entry->f_10 < (*object2))
      {
        handle = GT_LOAD_P(void, entry->f_c);
      }
      else
      {
        handle = GT_LOAD_P(void, entry->f_8);
        handle2 = entry;
      }
      entry = handle;
    }
    while (handle != 0);
  }
  return handle2;
}
