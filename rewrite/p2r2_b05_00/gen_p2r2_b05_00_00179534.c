/* GT PSP EBOOT 0x00179534 - leaf helper */
#include "p2r2_b05_00.h"
void *gen_p2r2_b05_00_00179534(Arg0Object_b293d0 *object, u32 value2, u32 value3, u32 value4)
{
  object->u32_0 = value2;
  object->u32_4 = value3;
  object->u32_8 = value4;
  object->u32_c = 0;
  return gt_ptr_from_u32(FUN_001794ac(object));
}
