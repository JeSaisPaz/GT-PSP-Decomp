/* GT PSP EBOOT 0x0041584c - leaf helper */
#include "p2r9s_b16_00.h"
u32 p2r9s_p2r9s_b16_00_0041584c(u32 *object, u32 value2, u32 value3, u32 value4, Arg4Object_29a010 *object5)
{
  Frame_0041584c frame;
  s32 offset;
  u32 word;
  void *aux_ptr;
  float result;
  (void) value2;
  (void) value3;
  (void) value4;
  word = object5->u32_4;
  aux_ptr = (void *) GT_LOAD_P(void, object5->voidptr_0);
  FUN_0021fc8c(&frame.slot_20, gt_ptr_from_u32(value2));
  offset = ((s32) word) >> 1;
  if ((word & 1) != 0)
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(void, frame.slot_20) + offset))), aux_ptr));
  }
  result = ((FnPtr_0041584c_ptr_0) aux_ptr)(GT_LOAD_P(void, frame.slot_20) + offset);
  FUN_00283eec(frame.slot_1c, result);
  if (object != frame.slot_1c)
  {
    FUN_00257ad8(object, frame.slot_1c[0]);
  }
  FUN_002579ec(frame.slot_1c);
  return FUN_002579ec(&frame.slot_20);
}
