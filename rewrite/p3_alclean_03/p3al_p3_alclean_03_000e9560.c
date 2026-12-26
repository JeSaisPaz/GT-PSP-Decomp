/* GT PSP EBOOT 0x000e9560 - leaf helper */
#include "p3_alclean_03.h"
void p3al_p3_alclean_03_000e9560(Arg0Object_c61867 *object)
{
  u8 *object_bytes = (u8 *) object;
  u32 result;
  LocalView_p3_alclean_03_000e9560_ptr *object_ptr;
  u32 *aux_ptr;
  s32 offset;
  s32 state;
  FUN_00332018(((void *) object) + 4, 0, 0xa0);
  object->u32_548 = 0xffffffff;
  object->u32_54c = 0xffffffff;
  object->u32_530 = 0;
  FUN_000eb408(object->u32_ac);
  object->u8_525 = 1;
  object->u32_53c = 0;
  object->u32_540 = 0;
  object->u32_4ec = 0;
  object->u32_4f0 = 0;
  object->u8_524 = 1;
  object->u32_208 = 0;
  object->u32_20c = 0;
  object->u32_51c = 0;
  object->u8_520 = 0;
  object->u8_522 = 0;
  object->u8_523 = 0;
  object->u8_554 = 0;
  object->u8_526 = 0;
  object->u8_527 = 0;
  object->u32_200 = 0;
  object->u32_518 = 0;
  object->u8_528 = 0;
  object->u8_529 = 0;
  object->u8_52a = 0;
  object->u16_128 = 0xffff;
  object->u32_130 = 0;
  object->u32_134 = 0;
  object->u16_12a = 0;
  object->u32_12c = 0;
  object->u32_500 = 0;
  object->u32_504 = 0;
  object->u8_52b = 0;
  object->u8_52c = 0;
  object->u32_124 = 0;
  object->u32_550 = 0;
  object->u32_180 = 0;
  object->u32_184 = 0;
  object->u16_17a = 0;
  object->u32_17c = 0;
  object->u32_510 = 0xffffffff;
  object->u8_52d = 0xff;
  object->u8_52e = 0xff;
  object->u16_178 = 0xffff;
  object->u32_4e0 = 0;
  object->u32_4e4 = 0;
  object->u8_514 = 0;
  object->u8_52f = 0xff;
  object->u32_4e8 = 0;
  FUN_000e9494(((void *) object) + 0x4c0);
  object_ptr = (void *) object;
  offset = 0;
  aux_ptr = (void *) object;
  do
  {
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 40);
    state = offset + 1;
    object_ptr->u32_468 = 0;
    object_ptr->u32_46c = 0;
    object_ptr->u32_488 = 0;
    object_ptr->u32_48c = 0;
    object_ptr = ((void *) object_ptr) + 8;
    *((object_bytes + offset) + 0x210) = 0;
    *((object_bytes + offset) + 0x460) = 0;
    *((object_bytes + offset) + 0x4b0) = 0;
    *((object_bytes + offset) + 0x4b4) = 0xff;
    *((object_bytes + offset) + 0x4ac) = 0;
    *((object_bytes + offset) + 0x4b8) = 0;
    *aux_ptr = 0;
    *((object_bytes + offset) + 0x4a8) = 0xff;
    offset = state;
  }
  while (state != 4);
  result = FUN_000eaeb0(GT_LOAD_P(u32, object->ptr_118));
  FUN_000e8b0c(object, result);
  return;
}
