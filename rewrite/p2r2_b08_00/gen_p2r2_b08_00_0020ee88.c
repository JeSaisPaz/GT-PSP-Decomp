/* GT PSP EBOOT 0x0020ee88 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020ee88(Arg0Object_59e790 *value)
{
  u32 offset;
  void *aux_ptr;
  s32 delta;
  s32 result;
  void *temp_ptr;
  void *call_ptr;
  void *cursor;
  value->u32_54 = 0x110;
  delta = value->s32_1b8 * 0x88000;
  offset = ((value->s32_1b8 * 0x14) + 0x3fU) & 0xffffffc0;
  result = (offset + delta) + 0x100400;
  value->u32_48 = 0x1e0;
  value->u32_50 = 0x200;
  value->u32_4c = 0x110;
  value->u32_1bc = 0x88000;
  aux_ptr = FUN_003274d8(0x40, result);
  GT_STORE_P(value->ptr_44 , aux_ptr);
  FUN_00332018(aux_ptr, 0, result);
  temp_ptr = GT_LOAD_P(void, value->voidptr_44);
  cursor = ((u8 *) temp_ptr) + offset;
  call_ptr = cursor + delta;
  FUN_00320d20(((void *) value) + 0x5c, temp_ptr, 0x14, value->u32_1b8);
  GT_STORE_P(value->ptr_58 , cursor);
  FUN_00320d20(((void *) value) + 0xa0, call_ptr, 0x2008, 0x80);
  FUN_3351_002c8f00(temp_ptr, value->u32_1b8, GT_LOAD_P(void, value->voidptr_58), value->u32_1bc);
  FUN_002c8f90(call_ptr, 0x80, 0, 0x2000);
  return;
}
