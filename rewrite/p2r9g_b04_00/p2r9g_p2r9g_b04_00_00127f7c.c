/* GT PSP EBOOT 0x00127f7c - leaf helper */
#include "p2r9g_b04_00.h"
void p2r9g_p2r9g_b04_00_00127f7c(Arg0Object_66b52a *object, u32 value2_word)
{
  s8 value2 = (s8) value2_word;
  u32 result;
  s32 offset;
  s32 delta;
  u32 call_result;
  u32 out_value;
  u32 status_value;
  object->s8_0 = value2;
  result = FUN_0036061c(value2 * 0x240);
  object->u32_4 = result;
  call_result = FUN_0036061c(object->s8_0 * 0x240);
  object->u32_8 = call_result;
  out_value = FUN_0036061c((s32) object->s8_0);
  object->u32_c = out_value;
  status_value = FUN_0036061c((s32) object->s8_0);
  object->u32_10 = status_value;
  if ('\0' < object->s8_0)
  {
    delta = 0;
    offset = object->s32_c;
    while (1)
    {
      *((u8 *) ((__INTPTR_TYPE__) (offset + delta))) = 0xff;
      *(((u8 *) GT_LOAD_P(void, object->voidptr_10)) + delta) = 0xff;
      delta = delta + 1;
      if (object->s8_0 <= delta)
        break;
      offset = object->s32_c;
    }

  }
  return;
}
