/* GT PSP EBOOT 0x0030c65c - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0030c65c(u32 value, Arg1Object_704f5d *value2)
{
  void *aux_ptr;
  (void) value;
  value2->u32_c = 0;
  if (((GT_LOAD_P(LocalView_p2_b12_00_NestedView_0030c65c_1, value2->ptr_8)->u32_b0 & 1) != 0) && (value2->u8_14 != '\0'))
  {
    aux_ptr = FUN_0031353c();
    GT_STORE_P(value2->ptr_c , aux_ptr);
    value2->u8_15 = 0;
  }
  return;
}
