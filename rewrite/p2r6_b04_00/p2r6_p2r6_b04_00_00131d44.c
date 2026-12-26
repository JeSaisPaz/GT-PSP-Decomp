/* GT PSP EBOOT 0x00131d44 - leaf helper */
#include "p2r6_b04_00.h"
u32 p2r6_p2r6_b04_00_00131d44(void *value, s32 value2, Arg2Object_9266ff *value3)
{
  s32 state;
  LocalView_p2r6_b04_00_00131d44_tmp2 *object_ptr;
  u32 result;
  s32 offset;
  u32 call_result;
  u64 code;
  state = FUN_0012e73c(value);
  if (value2 < state)
  {
    object_ptr = FUN_001323fc();
    call_result = object_ptr->u32_1dc;
    code = FUN_0012e730(value);
    result = FUN_f5f9_c0bf_001323fc();
    result = FUN_00132578(result, code);
    object_ptr = FUN_001346dc(call_result, result);
    if ((object_ptr != ((void *) ((__INTPTR_TYPE__) (-1)))) && ((offset = 0, 0 < state)))
    {
      do
      {
        FUN_00134984(call_result, ((void *) object_ptr) + offset, value3);
        offset = offset + 1;
        if (value3->s32_4 == (value2 + 1))
        {
          return 1;
        }
      }
      while (state != offset);
    }
  }
  return 0;
}
