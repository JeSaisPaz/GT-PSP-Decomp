/* GT PSP EBOOT 0x0031792c - leaf helper */
#include "p2r9s_b12_00.h"
LocalView_p2r9s_b12_00_0031792c_tmp *p2r9s_p2r9s_b12_00_0031792c(u32 value, u32 value2, u32 value3, u8 value4)
{
  LocalView_p2r9s_b12_00_0031792c_tmp *object_ptr;
  (void) value;
  (void) value2;
  (void) value3;
  object_ptr = (void *) fn_str_pdi_08d_0032a7dc(value, value2, value3);
  object_ptr->u8_c = value4;
  FUN_0032a214(object_ptr);
  return object_ptr;
}
