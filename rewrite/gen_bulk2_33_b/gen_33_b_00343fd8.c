/* GT PSP EBOOT 0x00343fd8 - leaf helper */
#include "gen_bulk2_33_b.h"

void gen_33_b_00343fd8(GenObj_33_b_arg0_82677e *value, u32 value2, u32 value3, u32 value4)
{
  GenObj_33_b_00343fd8_ptr *entry;
  void *handle;
  entry = gen_callee_00328b18(value->f_28, 0xc, 0x10);
  if (entry != 0)
  {
    entry->f_0 = value2;
    entry->f_4 = value3;
    entry->f_8 = value4;
  }
  handle = gen_callee_00328b18(value->f_28, 0xc, 0x10);
  if (handle != 0)
  {
    gen_callee_0044e4c4(handle, entry);
  }
  gen_callee_0031bbec(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value))))))))))))) + 0xc, handle);
  return;
}
