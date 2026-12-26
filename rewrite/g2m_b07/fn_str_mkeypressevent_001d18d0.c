/* GT PSP EBOOT 0x001d18d0 - leaf helper */
#include "g2m_b07.h"
void fn_str_mkeypressevent_001d18d0(u32 value, u32 value2, s32 value3, Arg3Object_bb0c7b *value4)
{
  Frame_001d18d0 frame;
  s32 state;
  LocalView_g2m_b07_001d18d0_ptr *object_ptr;
  if (value3 == 7)
  {
    fn_str_mkeyevent_001d1e94(value, value2, value3, value4);
    FUN_001d17ac(frame.slot_20, value2);
    if (GT_LOAD_P(LocalView_g2m_b07_NestedView_001d18d0_1, frame.slot_20[0]) == 0)
    {
      FUN_00257b7c(gen_str_004a2db0);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b07_001d18d0_ptr, value4->ptr_18);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004a2d48);
    }
    state = GT_LOAD_FN(Vcall_001d18d0_1, GT_LOAD_P(Vtable_001d18d0_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_g2m_b07_NestedView_001d18d0_1, frame.slot_20[0])->u8_3c = state != 0;
    FUN_002579ec(frame.slot_20);
  }
  return;
}
