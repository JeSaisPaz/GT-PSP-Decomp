/* GT PSP EBOOT 0x003d79ec - leaf helper */
#include "p2r7_b15_00.h"
void p2r7_p2r7_b15_00_003d79ec(Arg0Object_cd63f9 *object, u32 *object2, u32 value3, u32 value4)
{
  u8 *object_bytes = (u8 *) object;
  s32 offset;
  u32 word;
  s32 delta;
  u32 result;
  u32 call_result;
  u32 *aux_ptr;
  (void) value3;
  delta = ((u8 *) object2) - object_bytes;
  if (0xf < delta)
  {
    offset = (object_bytes - ((u8 *) object2)) + (delta * 2);
    do
    {
      delta = delta + (-8);
      aux_ptr = (u32 *) (((u8 *) object2) + (-8));
      word = object->u32_4;
      result = *aux_ptr;
      call_result = object2[-1];
      *aux_ptr = object->u32_0;
      offset = offset + (-8);
      object2[-1] = word;
      FUN_461b_003d7668(object, 0, delta >> 3, value4, result, call_result);
      object2 = aux_ptr;
    }
    while (0xf < offset);
  }
  return;
}
