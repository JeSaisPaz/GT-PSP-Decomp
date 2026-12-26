/* GT PSP EBOOT 0x001af704 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001af704(Arg0Object_a6b4c7 *value, u32 value2, u32 value3, u32 value4)
{
  LocalView_p2_b06_00_001af704_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001af704_ptr, value->ptr_11c);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001af704_1, GT_LOAD_P(Vtable_001af704_ptr, object_ptr->ptr_0)->ptr_130)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4);
  }
  fn_str_mmanager_001b8b40(value);
  return;
}
