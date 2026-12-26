/* GT PSP EBOOT 0x00126b78 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00126b78(Arg0Object_94a113 *object, s32 value2, s32 value3)
{
  s8 offset;
  s16 delta;
  if (value3 == 0)
  {
    return;
  }
  switch (value2)
  {
    default:
      return;

    case 1:
      delta = 2;
      break;

    case 2:
      delta = -2;
      break;

    case 3:
      object->u8_8 = 1;
      object->u8_9 = 0;
      object->u8_0 = object->u8_0 & 0x9d;
      return;

    case 4:
      object->u8_7 = object->u8_7 | 1;
      return;

    case 5:
      object->u8_a = 1;
      object->u8_b = 0;
      object->u8_0 = object->u8_0 & 0xfb;
      return;

    case 6:
      object->u8_e = 1;
      object->u8_f = 0;
      object->u8_0 = object->u8_0 & 0xef;
      return;

    case 7:
      object->u16_c = object->u16_c | 1;
      object->u8_0 = object->u8_0 & 0xf7;
      return;

    case 8:
      offset = '\x01';
      goto label_1;

    case 9:
      offset = -1;
      label_1:
    object->u8_2 = offset + object->u8_2;

      return;

    case 0xb:
      object->u8_7 = object->u8_7 | 2;
      return;

    case 0xc:
      object->u8_7 = object->u8_7 | 4;
      return;

    case 0xd:
      object->u8_7 = object->u8_7 | 8;
      return;

    case 0xe:
      object->u32_28 = object->u32_28 | 2;
      return;

    case 0x17:
      object->u32_24 = object->u32_24 | 0x40;
      return;

    case 0x18:
      object->u32_24 = object->u32_24 | 0x10;
      return;

    case 0x19:
      object->u32_24 = object->u32_24 | 0x20;
      return;

    case 0x1a:
      object->u32_24 = object->u32_24 | 0x80;
      return;

    case 0x1b:
      object->u32_24 = object->u32_24 | 0x100;
      return;

    case 0x1c:
      object->u32_28 = object->u32_28 | 1;
      return;

    case 0x1d:
      object->u32_28 = object->u32_28 | 0x10;
      return;

    case 0x1e:
      object->u32_28 = object->u32_28 | 0x20;
      return;

    case 0x1f:
      object->u32_28 = object->u32_28 | 4;
      return;

    case 0x20:
      object->u32_28 = object->u32_28 | 8;
      return;

    case 0x21:
      object->u32_24 = object->u32_24 | 2;
      return;

    case 0x22:
      object->u32_24 = object->u32_24 | 1;
      return;

    case 0x24:
      object->u32_20 = object->u32_20 | 0x80;
      return;

    case 0x25:

    case 0x26:

    case 0x27:

    case 0x28:

    case 0x29:

    case 0x2a:

    case 0x2b:

    case 0x2c:
      object->u32_38 = object->u32_38 | (1 << ((value2 - 0x25U) & 0x1f));
      return;

  }

  object->u8_1 = 0;
  object->u16_4 = delta + object->u16_4;
  object->u8_0 = object->u8_0 & 0xfe;
  return;
}
