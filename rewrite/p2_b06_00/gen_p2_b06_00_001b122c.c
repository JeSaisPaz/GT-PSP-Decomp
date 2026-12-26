/* GT PSP EBOOT 0x001b122c - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b122c(Arg0Object_2a8616 *value)
{
  LocalView_p2_b06_00_001b122c_ptr *object_ptr;
  for (object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b122c_ptr, value->ptr_84); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b122c_ptr, object_ptr->ptr_54))
  {
    GT_LOAD_FN(Vcall_001b122c_1, GT_LOAD_P(Vtable_001b122c_ptr, object_ptr->ptr_0)->ptr_19c)(object_ptr);
  }

  value->u32_9c = 0;
  return;
}
