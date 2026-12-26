/* GT PSP EBOOT 0x00251398 - leaf helper */
#include "g2m_b09.h"
void fn_str_ststring_00251398(u32 value, u32 value2, s32 value3, Arg3Object_8ad6e5 *object4)
{
  Frame_00251398 frame;
  u32 result;
  LocalView_g2m_b09_00251398_ptr *object_ptr;
  (void) value;
  (void) value2;
  if (value3 == 1)
  {
    FUN_002512f8(frame.slot_20, gt_ptr_from_u32(value2));
    if (GT_LOAD_P(LocalView_g2m_b09_NestedView_00251398_1, frame.slot_20[0]) == 0)
    {
      FUN_00257b7c(gen_str_004ab654);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b09_00251398_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab60c);
    }
    result = GT_LOAD_FN(Vcall_00251398_1, GT_LOAD_P(Vtable_00251398_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
    GT_LOAD_P(LocalView_g2m_b09_NestedView_00251398_1, frame.slot_20[0])->u32_38 = result;
    FUN_002579ec(frame.slot_20);
  }
  return;
}
