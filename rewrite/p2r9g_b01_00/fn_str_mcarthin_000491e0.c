/* GT PSP EBOOT 0x000491e0 - leaf helper */
#include "p2r9g_b01_00.h"
void fn_str_mcarthin_000491e0(u32 *object, u32 value2, s32 value3, Arg3Object_0744e4 *object4)
{
  Frame_000491e0 frame;
  s32 state;
  u32 result;
  LocalView_p2r9g_b01_00_000491e0_ptr *object_ptr;
  u64 call_result;
  if (value3 < 1)
  {
    FUN_00048868(&frame.slot_b4, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_000491e0_1, frame.slot_b4) == 0)
    {
      FUN_00257b7c(gen_str_00499094);
      result = 0;
    }
    else
    {
      result = GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_000491e0_1, frame.slot_b4)->u32_1c;
    }
    FUN_0012bfe0(GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_000491e0_1, frame.slot_b4)->u32_18, result, frame.slot_ac, 0x80);
    FUN_1eba_002579ec(&frame.slot_b4);
    FUN_00381eb8(&frame.slot_bc, frame.slot_ac, frame.slot_be);
    FUN_002692d4(&frame.slot_b8, &frame.slot_bc);
    if (object != (&frame.slot_b8))
    {
      FUN_00257ad8(object, frame.slot_b8);
    }
    FUN_1eba_002579ec(&frame.slot_b8);
    if (((GT_LOAD_P(u8, frame.slot_bc) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_bc) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_bc) + (-0xc), &frame.slot_c0);
    }
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b01_00_000491e0_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_0049908c);
      state = 0;
    }
    else
    {
      state = GT_LOAD_P(Vtable_000491e0_ptr, object_ptr->ptr_0);
    }
    GT_LOAD_FN(Vcall_000491e0_1, GT_LOAD_P(Vtable_000491e0_ptr, object_ptr->ptr_0)->ptr_c)(frame.slot_ac, object_ptr);
    call_result = FUN_0012c170(GT_LOAD_P(u8, frame.slot_ac[0]));
    FUN_70d5_00048868(&frame.slot_b0, value2);
    if (GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_000491e0_2, frame.slot_b0) == 0)
    {
      FUN_00257b7c(gen_str_00499094);
      (void) call_result;
    }
    else
    {
      GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_000491e0_2, frame.slot_b0)->s32_18 = (s32) call_result;
    }
    GT_LOAD_P(LocalView_p2r9g_b01_00_NestedView_000491e0_2, frame.slot_b0)->s32_1c = (s32) (((u64) call_result) >> 0x20);
    FUN_1eba_002579ec(&frame.slot_b0);
    if (((GT_LOAD_P(u8, frame.slot_ac[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_ac[0]) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_ac[0]) + (-0xc), &frame.slot_bf);
    }
  }
  return;
}
