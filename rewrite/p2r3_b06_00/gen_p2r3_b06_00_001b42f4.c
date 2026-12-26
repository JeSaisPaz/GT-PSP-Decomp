/* GT PSP EBOOT 0x001b42f4 - leaf helper */
#include "p2r3_b06_00.h"
void gen_p2r3_b06_00_001b42f4(Arg0Object_e727ed *value, u32 value2)
{
  LocalView_p2r3_b06_00_001b42f4_tmp *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r3_b06_00_001b42f4_tmp, value->ptr_120);
  if (object_ptr != 0)
  {
    object_ptr->u32_e0 = object_ptr->u32_e0 & 0xffffbfff;
  }
  if (value->s32_124 != 0)
  {
    object_ptr = FUN_001fc8bc(value->s32_124);
    FUN_0031c7ac(((void *) value) + 0x138, 0, object_ptr);
    if (object_ptr != 0)
    {
      fn_str_selected_item_9e43_001b3a08(value, value2);
    }
  }
  value->u8_158 = 0;
  return;
}
