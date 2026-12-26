/* GT PSP EBOOT 0x0012c918 - leaf helper */
#include "b04_course_04.h"
s64 gen_b04_course_04_0012c918(u32 value)
{
  u32 record[16];
  u32 result;
  s32 state;
  s64 status;
  result = FUN_001323fc();
  status = FUN_001324ac(result, value, 0);
  if (status == (-1))
  {
    result = FUN_001323fc();
    status = FUN_001324ac(result, value, 0x26);
    if (status != (-1))
    {
      result = FUN_001323fc();
      state = FUN_001328dc(result, (u64) status);
      if (state != 0)
      {
        result = FUN_001323fc();
        FUN_00132584(result, (u64) status, record);
        /* the record starts with the code read next (asm: lw s0,0(sp); lw s1,4(sp)) */
        status = ((u64) record[1] << 32) | record[0];
        goto label_1;
      }
    }
    result = 0;
  }
  else
  {
    label_1:
    result = FUN_001323fc();

    FUN_00132584(result, (u64) status, (u8 *) record + 24);
    result = FUN_001323fc();
    result = FUN_001325f8(result, (u64) status);
  }
  return result;
}
