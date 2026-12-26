/* GT PSP EBOOT 0x001c01bc - leaf helper */
#include "b07_proj_r2_00.h"
u32 gen_b07_proj_r2_00_001c01bc(Arg0Object_68add4 *value)
{
  void *aux_ptr;
  FUN_00174950(value);
  aux_ptr = FUN_0031d2b4(0);
  GT_STORE_P(value->ptr_26c , aux_ptr);
  return FUN_0031e1b4(((void *) value) + 0x208, ((void *) value) + 0x240);
}
