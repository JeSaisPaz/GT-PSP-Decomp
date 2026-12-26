/* GT PSP EBOOT 0x00294cdc - leaf helper */
#include "p2r9_b10_00.h"
s32 p2r9_p2r9_b10_00_00294cdc(Arg0Object_743a59 *value, void *value2, s32 value3, s32 value4)
{
  Frame_00294cdc frame;
  s32 state;
  u8 *cursor;
  LocalView_p2r9_b10_00_00294cdc_ptr *object_ptr;
  s32 offset;
  offset = -1;
  if (value3 != value4)
  {
    offset = value3 + ((value4 - value3) / 2);
    object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(LocalView_p2r9_b10_00_00294cdc_ptr, value->ptr_14)) + (offset * 4)))));
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ae328);
      cursor = 0;
    }
    else
    {
      (void) cursor;
    }
    GT_LOAD_FN(Vcall_00294cdc_1, GT_LOAD_P(Vtable_00294cdc_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_2c, object_ptr);
    cursor = (u8 *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_2c)[0]);
    state = FUN_aae9_fix8ae8f5_00331fd8(value2, ((u32 *) frame.slot_2c)[0]);
    if (state != 0)
    {
      if (state < 0)
      {
        offset = p2r9_p2r9_b10_00_00294cdc(value, value2, value3, offset);
        cursor = (u8 *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_2c)[0]);
      }
      else
      {
        offset = p2r9_p2r9_b10_00_00294cdc(value, value2, offset + 1, value4);
        cursor = (u8 *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_2c)[0]);
      }
    }
    if ((cursor + (-0xc)) == gen_arru8_00570fd0)
    {
      return offset;
    }
    state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
    if (0 < state)
    {
      return offset;
    }
    FUN_0038142c(cursor + (-0xc), frame.slot_30);
  }
  return offset;
}
