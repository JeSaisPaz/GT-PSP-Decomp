/* GT PSP EBOOT 0x002a0748 - leaf helper */
#include "r5u_core.h"

void *r5u_core_002a0748(void *value, R5uObj_002a0748_object2 *object2)
{
  R5uFrame_002a0748 frame;
  s8 *entry;
  s8 *entry2;
  if ((((R5uHdr_002a0748 *) ((u8 *) GT_LOAD_P(void, object2->f_0) - 0xc))->f_0) == 0)
  {
    r5u_callee2_00384f44(value, object2);
  }
  else
  {
    r5u_callee_00377b6c(frame.f_41f, GT_LOAD_P(void, object2->f_0));
    entry2 = frame.f_41f;
    if ((((((s32) frame.f_41f[0]) - 0x41U) < 0x1a) || ((((s32) frame.f_41f[0]) - 0x61U) < 0x1a)) && ((entry2 = frame.f_41f + 2, frame.f_41f[1] != ':')))
    {
      entry2 = frame.f_41f;
    }
    entry = r5u_callee_003789e4(entry2, 0x2f);
    if (entry == 0)
    {
      entry2[1] = r5u_u8_004aed9d;
      entry2[0] = r5u_u8_004aed9c;
    }
    else
      if (entry[0] == '/')
    {
      do
      {
        entry2 = entry;
        entry = entry2 - 1;
      }
      while (entry[0] == '/');
      entry2[0] = '\0';
    }
    else
    {
      entry[1] = '\0';
    }
    r5u_callee2_00381eb8(value, frame.f_41f, &frame.f_420);
  }
  return value;
}
