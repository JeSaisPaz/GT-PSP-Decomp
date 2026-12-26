/* GT PSP EBOOT 0x001c4818 - leaf helper */
#include "b07_proj_r2_00.h"
u32 fn_str_basic_string_substr_001c4818(u32 value, Arg1Object_8c0040 *object2, Arg1Object_8c0040 *object3)
{
  Frame_001c4818 frame;
  u8 word;
  u32 result;
  u32 state;
  u32 *aux_ptr;
  s32 offset;
  u32 status;
  s32 delta;
  delta = *((s32 *) (GT_LOAD_P(u8, object2->ptr_0) + (-0xc)));
  offset = *((s32 *) (GT_LOAD_P(u8, object3->ptr_0) + (-0xc)));
  FUN_1eba_00384f44(&frame.slot_34, object2);
  if (offset <= delta)
  {
    state = delta - offset;
    if ((*((u32 *) (GT_LOAD_P(u8, object2->ptr_0) + (-0xc)))) < state)
    {
      FUN_00356edc(gen_str_004a263c);
    }
    fn_str_basic_string_basic_string_0038996c(&frame.slot_38, object2, state, offset);
    status = *((u32 *) (GT_LOAD_P(u8, object3->ptr_0) + (-0xc)));
    frame.slot_30 = status;
    state = *((u32 *) (GT_LOAD_P(u8, frame.slot_38) + (-0xc)));
    aux_ptr = frame.slot_2c;
    if (status <= state)
    {
      aux_ptr = &frame.slot_30;
    }
    frame.slot_2c[0] = state;
    offset = FUN_a961_00332170(GT_LOAD_P(u8, object3->ptr_0), GT_LOAD_P(u8, frame.slot_38), *aux_ptr);
    word = 1;
    if ((offset == 0) && ((word = 0, status != state)))
    {
      word = 1;
    }
    if (((GT_LOAD_P(u8, frame.slot_38) + (-0xc)) != gen_arru8_00570fd0) && ((offset = FUN_0035c804(GT_LOAD_P(u8, frame.slot_38) + (-4), 0xffffffff), offset < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_38) + (-0xc), frame.slot_3e);
    }
    if (!word)
      goto label_1;
  }
  FUN_00385054(&frame.slot_34, object3);
  label_1:
  offset = FUN_002a03cc(&frame.slot_34);

  if (offset == 0)
  {
    result = FUN_00258c40(value);
    FUN_00385124(&frame.slot_3c, result, &frame.slot_34);
    FUN_6c6e_003815e0(&frame.slot_34, &frame.slot_3c);
    if (((GT_LOAD_P(u8, frame.slot_3c) + (-0xc)) != gen_arru8_00570fd0) && ((offset = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), offset < 1)))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_3f);
    }
  }
  FUN_002a18d4(value, &frame.slot_34);
  if (((GT_LOAD_P(u8, frame.slot_34) + (-0xc)) != gen_arru8_00570fd0) && ((offset = FUN_0035c804(GT_LOAD_P(u8, frame.slot_34) + (-4), 0xffffffff), offset < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_34) + (-0xc), &frame.slot_40);
  }
  return value;
}
