/* GT PSP EBOOT 0x0031d5b8 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_0031d5b8(Arg0Object_832bb8 *object, s16 value2, Arg2Object_cbb241 *value3, Arg3Object_ecf8f3 *value4, u16 *object5)
{
  u32 offset;
  u16 word;
  s16 delta;
  s16 distance;
  s32 stride;
  s16 *aux_ptr;
  LocalView_p2r9g_b12_00_0031d5b8_ptr2 *object_ptr;
  s16 *temp_ptr;
  temp_ptr = &object->s16_4;
  if (value3 == 0)
  {
    object_ptr = ((void *) object) + 8;
    object->s16_4 = 4;
    object->s16_6 = 0;
  }
  else
  {
    word = value3->u16_2;
    stride = (((u32) word) * 2) + 4;
    FUN_00375a88(temp_ptr, value3, stride);
    object_ptr = (LocalView_p2r9g_b12_00_0031d5b8_ptr2 *) ((((u8 *) temp_ptr) + (word * 2)) + 4);
    object->s16_4 = (s16) stride;
  }
  if (value4 == 0)
  {
    aux_ptr = ((void *) object_ptr) + 6;
    object_ptr->s16_0 = 6;
    object_ptr->s16_2 = 0;
    object_ptr->u8_4 = 0;
  }
  else
  {
    stride = ((s32) (value4->u8_4 + 7)) >> 3;
    offset = (stride + 6U) & 0xfffffffe;
    FUN_00332018(object_ptr, 0, offset);
    FUN_00375a88(object_ptr, value4, stride + 5);
    aux_ptr = (s16 *) (((u8 *) object_ptr) + offset);
    object_ptr->s16_0 = (s16) offset;
  }
  if ((object5 == 0) || ((*object5) == 0))
  {
    distance = ((s16) ((__INTPTR_TYPE__) aux_ptr)) + 2;
    *aux_ptr = 2;
  }
  else
  {
    offset = ((*object5) + 1) & 0xfffffffe;
    FUN_00332018(aux_ptr, 0, offset);
    FUN_00375a88(aux_ptr, object5, *object5);
    delta = (s16) offset;
    distance = ((s16) ((__INTPTR_TYPE__) aux_ptr)) + delta;
    *aux_ptr = delta;
  }
  object->s16_2 = value2;
  object->s16_0 = (distance - ((s16) ((__INTPTR_TYPE__) temp_ptr))) + 4;
  return;
}
