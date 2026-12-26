/* GT PSP EBOOT 0x0012bda0 - leaf helper */
#include "b04_course_03.h"
s64 gen_b04_course_03_0012bda0(u32 value, u32 value2, u32 value3)
{
  Frame_0012bda0 frame;
  u32 word;
  u32 result;
  s32 state;
  s64 status;
  (void) value;
  status = FUN_e43a_0012b95c(value, value2, value3);
  if (status == (-1))
  {
    return 0xffffffff;
  }
  word = 0xffffffff;
  switch (value2)
  {
    case 0:

    case 6:

    case 7:

    case 9:

    case 0xc:

    case 0x1a:

    case 0x1d:

    case 0x1e:
      goto label_1;

    case 1:

    case 2:

    case 4:

    case 5:

    case 0x15:

    case 0x16:

    case 0x17:

    case 0x18:
      result = FUN_001323fc();
      state = FUN_e041_00132584(result, (u64) status, &frame);
      word = frame.slot_b0 & 0xffff;
      break;

    case 3:

    case 10:
      result = FUN_001323fc();
      state = FUN_e041_00132584(result, (u64) status, &frame);
      frame.slot_90 = frame.slot_a4;
      goto label_2;

    case 8:

    case 0x1b:
      result = FUN_001323fc();
      state = FUN_e041_00132584(result, (u64) status, &frame);
      word = frame.slot_b0 >> 0x10;
      goto label_3;

    case 0xb:
      result = FUN_001323fc();
      state = FUN_e041_00132584(result, (u64) status, &frame);
      label_2:
    word = (u32) frame.slot_90;

      break;

    case 0xd:

    case 0xe:
      result = FUN_001323fc();
      state = FUN_e041_00132584(result, (u64) status, &frame);
      word = frame.slot_b0;
      break;

    case 0xf:

    case 0x10:

    case 0x11:

    case 0x12:

    case 0x13:

    case 0x14:

    case 0x1c:
      result = FUN_001323fc();
      state = FUN_e041_00132584(result, (u64) status, &frame);
      word = (u32) frame.slot_ac;
      goto label_3;

    case 0x19:
      result = FUN_001323fc();
      state = FUN_e041_00132584(result, (u64) status, &frame);
      word = (u32) frame.slot_78;
      label_3:
    if (state != 0)
    {
      return word;
    }

      goto label_1;

    case 0x1f:
      return 30000;

    default:
      goto label_4;

  }

  if (state == 0)
  {
    label_1:
    word = 0xffffffff;

  }
  label_4:
  return word;

}
