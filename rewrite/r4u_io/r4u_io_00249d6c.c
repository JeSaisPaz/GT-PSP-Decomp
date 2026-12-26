/* GT PSP EBOOT 0x00249d6c - leaf helper */
#include "r4u_io.h"

void r4u_io_00249d6c(R4uObj_00249d6c_value *value)
{
  void *handle;
  handle = (void *) ((u8 *) value + value->f_8);
  GT_STORE_P(value->f_c_ptr , (void *) ((u8 *) value + (u32) value->f_c));
  GT_STORE_P(value->f_8_ptr , handle);
  r4u_callee_002f371c(handle, 0);
  r4u_callee_002f3b0c(handle, 0xffffffff);
  return;
}
