/* GT PSP EBOOT 0x002c7acc - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c7acc(R5uObj_002c7acc_value *value)
{
  s32 offset;
  s32 state;
  void *handle;
  handle = ((void *) value) + 0xa8;
  r5u_callee_00330888(handle);
  offset = sceUtilityNetconfGetStatus();
  if ((((u8) value->f_a5) == '\0') || ((offset - 1U) < 4))
  {
    state = 0;
    if (offset == 2)
    {
      state = sceUtilityNetconfUpdate(1);
    }
    if ((((offset != 3) && ((-1) < state)) || ((state = sceUtilityNetconfShutdownStart(), (-1) < state))) && ((offset == 0) && (((u8) value->f_a4) != '\0')))
    {
      value->f_a4_u8 = 0;
      r5u_callee_00330ca0(handle);
    }
  }
  else
  {
    offset = sceUtilityNetconfInitStart(((void *) value) + 0x60);
    if ((-1) < offset)
    {
      value->f_a4_u8 = 1;
    }
    value->f_a5_u8 = 0;
  }
  return r5u_callee2_00330b24(handle);
}
