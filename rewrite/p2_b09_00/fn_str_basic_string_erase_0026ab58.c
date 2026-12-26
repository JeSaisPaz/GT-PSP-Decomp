/* GT PSP EBOOT 0x0026ab58 - leaf helper */
#include "p2_b09_00.h"
void fn_str_basic_string_erase_0026ab58(u32 *object, Arg1Object_51d8eb *object2)
{
  Frame_0026ab58 frame = {0}; /* EBOOT leaves this stack frame unwritten; 0 matches the allowed deterministic choice. */
  u32 offset;
  u32 state;
  s32 status;
  u32 result;
  LocalView_p2_b09_00_0026ab58_ptr *object_ptr;
  u32 delta;
  s32 mode;
  object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0026ab58_ptr, object2->ptr_0);
  if (object_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ac6b8);
  }
  GT_LOAD_FN(Vcall_0026ab58_1, GT_LOAD_P(Vtable_0026ab58_ptr, object_ptr->ptr_0)->ptr_c)(&frame.slot_18, object_ptr);
  FUN_00384f44(&frame.slot_14, &frame.slot_18);
  offset = FUN_003fc8dc(&frame.slot_14, gen_arru8_004ac7c4, 0xffffffff, 1);
  if (offset != 0xffffffff)
  {
    state = (*((u32 *) (GT_LOAD_P(u8, frame.slot_14) + (-0xc)))) - offset;
    if ((*((u32 *) (GT_LOAD_P(u8, frame.slot_14) + (-0xc)))) < offset)
    {
      delta = offset; /* original keeps the first search offset in a1 and len-offset in v0 across shared 0x356edc/0x38234c path (0x26abdc-0x26ac50) */
      goto label_1;
    }
    result = 1;
    if (state < 2)
    {
      result = state;
    }
    FUN_0038234c(&frame.slot_14, offset, result, 0);
  }
  delta = FUN_003fc8dc(&frame.slot_14, gen_arru8_004ac7c8, 0xffffffff, 1);
  if (delta != 0xffffffff)
  {
    state = (*((u32 *) (GT_LOAD_P(u8, frame.slot_14) + (-0xc)))) - delta;
    if ((*((u32 *) (GT_LOAD_P(u8, frame.slot_14) + (-0xc)))) < delta)
    {
      label_1:
      FUN_73c9_00356edc(gen_str_004ac740);

    }
    result = 1;
    if (state < 2)
    {
      result = state;
    }
    FUN_0038234c(&frame.slot_14, delta, result, 0);
  }
  FUN_002692d4(&frame.slot_1c, &frame.slot_14);
  if (object != (&frame.slot_1c))
  {
    FUN_00257ad8(object, frame.slot_1c);
  }
  FUN_002579ec(&frame.slot_1c);
  if (((GT_LOAD_P(u8, frame.slot_14) + (-0xc)) != gen_arru8_00570fd0) && ((status = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_14) + (-4), 0xffffffff), status < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_14) + (-0xc), frame.slot_1f);
  }
  if (((GT_LOAD_P(u8, frame.slot_18) + (-0xc)) != gen_arru8_00570fd0) && ((mode = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_18) + (-4), 0xffffffff), mode < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_18) + (-0xc), &frame.slot_20);
  }
  return;
}
