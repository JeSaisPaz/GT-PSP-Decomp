/* GT PSP EBOOT 0x0041ad14 - leaf helper */
#include "gen_bulk2_3d_u.h"

void *gen_3d_u_0041ad14(GenObj_3d_u_arg0_0bee44 *value, s32 *object2)
{
  void *handle;
  GenObj_3d_u_0041ad14_tmp2 *entry;
  void *handle2;
  handle2 = ((void *) value) + 4;
  if (GT_LOAD_P(GenObj_3d_u_0041ad14_tmp2, value->f_8) != 0)
  {
    entry = GT_LOAD_P(GenObj_3d_u_0041ad14_tmp2, value->f_8);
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
