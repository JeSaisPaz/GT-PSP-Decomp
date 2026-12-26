/* GT PSP EBOOT 0x0033ae18 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033ae18(GenObj_2c_u_nt_arg0_a093de *value, s32 value2)
{
  s8 *handle;
  u32 *handle2;
  void *handle3;
  GenObj_2c_u_nt_0033ae18_tmp2 *entry;
  s32 offset;
  if (value->f_24 != 0)
  {
    offset = 0;
    handle3 = value;
    entry = (void *) value;
    while (handle = ((void *) handle3) + 0x20, handle3 = ((void *) handle3) + 1, ((*handle) == '\0') || (value2 != entry->f_10))
    {
      offset = offset + 1;
      entry = ((void *) entry) + 4;
      if (value->f_24 == offset)
      {
        return 0;
      }
    }

    if (offset < 0)
    {
      return 0;
    }
    handle2 = GT_LOAD_P(u32, *((GT_PTR32(u32) *) (((void *) value) + (offset * 4))));
    if (handle2 != 0)
    {
      return *handle2;
    }
  }
  return 0;
}
