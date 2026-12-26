/* GT PSP EBOOT 0x001b4c18 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b4c18(Arg0Object_735db5 *value, u32 value2)
{
  LocalView_p2_b06_00_001b4c18_tmp *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b4c18_tmp, value->ptr_c);
  while (object_ptr != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b4c18_tmp, object_ptr->ptr_54);
    FUN_fixddb60b_001b4bb4(value, value2, GT_LOAD_P(LocalView_p2_b06_00_001b4c18_tmp, value->ptr_c));
  }

  return;
}
