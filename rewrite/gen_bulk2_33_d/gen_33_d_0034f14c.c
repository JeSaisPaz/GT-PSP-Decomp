/* GT PSP EBOOT 0x0034f14c - leaf helper */
#include "gen_bulk2_33_d.h"

void gen_33_d_0034f14c(GenObj_33_d_arg0_89d89f *value)
{
  void *handle;
  s32 offset;
  if (value->f_4 != 0)
  {
    offset = 0;
    handle = value;
    do
    {
      handle = ((void *) handle) + 0x20;
      offset = offset + 1;
      gen_callee_0034ef58(handle, (s32) (((void *) value) - ((void *) GT_LOAD_P(GenObj_33_d_arg0_89d89f, value->f_1c))));
    }
    while (offset < ((s32) ((u32) value->f_4_u16)));
  }
  GT_STORE_P(value->f_1c , value);
  return;
}
