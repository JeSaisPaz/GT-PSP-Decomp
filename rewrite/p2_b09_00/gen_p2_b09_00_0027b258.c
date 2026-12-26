/* GT PSP EBOOT 0x0027b258 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_0027b258(u32 *object, u32 value2, s32 value3, u32 value4)
{
  Frame_0027b258 frame;
  u32 result;
  s32 state;
  FnPtr_0027b258_ptr word;
  Vtable_0027b258_tmp2 *object_ptr;
  (void) value2;
  if (value3 == 0)
  {
    /* a0 = sp+0xc: 0x2783a4 fills slot_34; a1 passes through */
    FUN_002783a4(&frame.slot_34, value2);
    if (GT_LOAD_P(LocalView_p2_b09_00_0027b258_obj1, frame.slot_34) == 0)
    {
      FUN_00257b7c(gen_str_004ad360);
    }
    result = FUN_73c9_00277db0(GT_LOAD_P(LocalView_p2_b09_00_0027b258_obj1, frame.slot_34));
    FUN_d690_00381eb8(&frame.slot_3c, result, frame.slot_3f);
    FUN_002692d4(&frame.slot_38, &frame.slot_3c);
    if (object != (&frame.slot_38))
    {
      FUN_00257ad8(object, frame.slot_38);
    }
    FUN_002579ec(&frame.slot_38);
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_40);
    }
    FUN_002579ec(&frame.slot_34);
  }
  else
    if (value3 == 1)
  {
    FUN_002783a4(&frame.slot_34, value2);
    FUN_00268410(frame.slot_30, value4);
    if (GT_LOAD_P(LocalView_p2_b09_00_0027b258_obj1, frame.slot_34) == 0)
    {
      FUN_00257b7c(gen_str_004ad360);
    }
    object_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2_b09_00_0027b258_obj1, frame.slot_34)))[0]);
    word = GT_LOAD_FN(FnPtr_0027b258_ptr, object_ptr->ptr_108);
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_004ad370);
    }
    result = FUN_00267f80(frame.slot_30[0]);
    (*word)(GT_LOAD_P(LocalView_p2_b09_00_0027b258_obj1, frame.slot_34), result);
    FUN_4202_002579ec(frame.slot_30);
    FUN_002579ec(&frame.slot_34);
  }
  return;
}
