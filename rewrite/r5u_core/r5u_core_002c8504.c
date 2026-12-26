/* GT PSP EBOOT 0x002c8504 - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002c8504(R5uObj_002c8504_value *value)
{
  s32 offset;
  void *handle;
  handle = ((void *) value) + 0x60;
  r5u_callee_00330888(handle);
  offset = sceUtilityMsgDialogGetStatus();
  if ((((u8) value->f_8c) == '\0') || ((offset - 1U) < 4))
  {
    if (offset == 2)
    {
      sceUtilityMsgDialogUpdate(1);
    }
    else
      if (offset == 3)
    {
      sceUtilityMsgDialogShutdownStart();
    }
    else
      if ((offset == 0) && (((u8) value->f_8d) != '\0'))
    {
      value->f_8d_u8 = 0;
      value->f_94 = value->f_2d8;
      r5u_callee_00330ca0(handle);
    }
  }
  else
  {
    value->f_8c_u8 = 0;
    offset = sceUtilityMsgDialogInitStart(((void *) value) + 0x98);
    value->f_90 = offset;
    if (offset == 0)
    {
      value->f_8d_u8 = 1;
    }
  }
  return r5u_callee2_00330b24(handle);
}
