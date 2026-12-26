/* GT PSP EBOOT 0x00415a58 - leaf helper */
#include "p2r9s_b16_00.h"
u32 p2r9s_p2r9s_b16_00_00415a58(u32 *object, u32 value2, u32 value3, u32 value4, Arg4Object_29a010 *object5)
{
  Frame_00415a58 frame;
  s32 offset;
  u32 word;
  void *aux_ptr;
  s32 state;
  (void) value2;
  (void) value3;
  (void) value4;
  word = object5->u32_4;
  aux_ptr = (void *) GT_LOAD_P(void, object5->voidptr_0);
  FUN_0021fc8c(&frame.slot_2c, gt_ptr_from_u32(value2));
  offset = ((s32) word) >> 1;
  if ((word & 1) != 0)
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) GenPmfLookupPtr(GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(void, frame.slot_2c) + offset))), aux_ptr));
  }
  ((FnPtr_00415a58_ptr_0) aux_ptr)(&frame.slot_28, GT_LOAD_P(void, frame.slot_2c) + offset);
  FUN_002692d4(&frame.slot_24, &frame.slot_28);
  if (object != (&frame.slot_24))
  {
    FUN_70d5_00257ad8(object, frame.slot_24);
  }
  FUN_002579ec(&frame.slot_24);
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_28), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_28) + (-0xc), frame.slot_30);
  }
  return FUN_002579ec(&frame.slot_2c);
}
