/* GT PSP EBOOT 0x00324524 - prime the audio decode buffer and report its status */
#include "gen_bulk2_2c_p.h"

u32 gen_2c_p_00324524(GenObj_2c_p_arg0_236efa *object)
{
  s32 check_result;
  s32 remaining;
  u8 *cursor_bytes;
  u32 status;

  if (0 < object->f_4)
  {
    check_result = gen_callee_00324470(object);
    if (check_result != 0)
    {
      return 1;
    }
    if ((0 < object->f_4) && (0xffff < object->f_64))
    {
      object->f_64 = 0xffff;
      remaining = 0x8000;
      object->f_58 = 0;
      gen_callee_003232a0(object);
      cursor_bytes = (u8 *)GT_LOAD_P(void, object->f_5c) + 0x7fff;
      do
      {
        remaining = remaining - 1;
        gen_callee_003232d4(object, *cursor_bytes);
        cursor_bytes = cursor_bytes + 1;
      }
      while (remaining != 0);
    }
  }
  status = gen_callee_003239bc(object);
  return status;
}
