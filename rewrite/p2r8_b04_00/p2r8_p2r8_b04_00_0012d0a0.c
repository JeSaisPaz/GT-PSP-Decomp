/* GT PSP EBOOT 0x0012d0a0 - leaf helper */
#include "p2r8_b04_00.h"
u32 p2r8_p2r8_b04_00_0012d0a0(u32 value, s32 value2, void *value3, s32 value4)
{
  LocalView_p2r8_b04_00_0012d0a0_tmp *object_ptr;
  u32 result;
  u32 call_result;
  s32 state;
  LocalView_p2r8_b04_00_0012d0a0_tmp *item_ptr;
  state = FUN_0012d044(value);
  if ((state < 0) || (state <= value2))
  {
    return 0xffffffff;
  }
  result = FUN_f5f9_001323fc();
  item_ptr = FUN_001326ec(result, value);
  object_ptr = GT_LOAD_P(void, item_ptr->voidptr_4);
  FUN_5697_00378830(value3, (((u8 *) (((void *) object_ptr) + (object_ptr->s32_4 * 8))) + (*((s32 *) (((u8 *) (((void *) object_ptr) + (value2 * 8))) + 0x10)))) + 0x12, value4);
  *((((u8 *) value3) + value4) + (-1)) = 0;
  call_result = FUN_9c7e_00331f60(value3);
  return call_result;
}
