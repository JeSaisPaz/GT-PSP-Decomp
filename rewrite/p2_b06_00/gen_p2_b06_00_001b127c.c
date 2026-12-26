/* GT PSP EBOOT 0x001b127c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b127c(Arg0Object_ed4e58 *value)
{
  LocalView_p2_b06_00_001b127c_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b127c_ptr, value->ptr_84);
  while (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_001b127c_1, GT_LOAD_P(Vtable_001b127c_ptr, object_ptr->ptr_0)->ptr_19c)(object_ptr);
    if ((value->u32_60 & 0x80000) == 0)
    {
      GT_LOAD_FN(Vcall_001b127c_1, GT_LOAD_P(Vtable_001b127c_ptr, object_ptr->ptr_0)->ptr_1b0)(object_ptr);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b127c_ptr, object_ptr->ptr_54);
    }
    else
    {
      GT_LOAD_FN(Vcall_001b127c_1, GT_LOAD_P(Vtable_001b127c_ptr, object_ptr->ptr_0)->ptr_1b4)(object_ptr);
      object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b127c_ptr, object_ptr->ptr_54);
    }
  }

  return;
}
