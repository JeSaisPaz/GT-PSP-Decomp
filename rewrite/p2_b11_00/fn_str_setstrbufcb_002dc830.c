/* GT PSP EBOOT 0x002dc830 - leaf helper */
#include "p2_b11_00.h"
void fn_str_setstrbufcb_002dc830(u32 value, u32 value2, s32 value3, u32 value4)
{
  Frame_002dc830 frame;
  s16 state;
  LocalView_p2_b11_00_002dc830_tmp *object_ptr;
  FnPtr_002dc830_ptr status;
  object_ptr = fn_sgxsnd_b61c_002d9cd4(value, gen_str_0048d198);
  if (object_ptr != 0)
  {
    if ((-1) < object_ptr->s16_22)
    {
      FUN_002d6528((s32) object_ptr->s16_22);
      object_ptr->u16_22 = 0xffff;
    }
    if (0 < value3)
    {
      state = FUN_002d6488(value2, value3, value4);
      object_ptr->s16_22 = state;
      if ((-1) < state)
      {
        status = GT_LOAD_FN(FnPtr_002dc830_ptr, GT_LOAD_P(Vtable_002dc830_obj1, ((LocalView_p2_b11_00_002dc830_obj1 *) (((void *) object_ptr) + 0x90))->ptr_0)->ptr_1c);
        if (status != 0)
        {
          (*status)(object_ptr, &frame.slot_30, frame.slot_2c);
          fn_str_alignbuf_8bcf_002d6644((s32) object_ptr->s16_22, frame.slot_30, frame.slot_2c[0]);
        }
      }
    }
  }
  return;
}
