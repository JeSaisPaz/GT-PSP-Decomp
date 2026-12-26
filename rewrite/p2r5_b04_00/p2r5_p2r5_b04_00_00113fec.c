/* GT PSP EBOOT 0x00113fec - leaf helper */
#include "p2r5_b04_00.h"
void p2r5_p2r5_b04_00_00113fec(void *value, Arg1Object_dcc0bc *object2, s32 value3)
{
  LocalView_p2r5_b04_00_00113fec_tmp *object_ptr;
  object_ptr = FUN_00123e44(*((u32 *) (((value3 * 4) + value) + 8)));
  object2->f32_0 = GenBitsF32((u32) object_ptr->u32_5c);
  object2->f32_4 = GenBitsF32((u32) object_ptr->u32_60);
  object2->f32_8 = GenBitsF32((u32) object_ptr->u32_64);
  object2->f32_c = GenBitsF32((u32) object_ptr->u32_68);
  return;
}
