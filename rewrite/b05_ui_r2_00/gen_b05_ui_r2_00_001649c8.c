/* GT PSP EBOOT 0x001649c8 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001649c8(Arg0Object_fd0d94 *object, u32 value2, u32 value3)
{
  s32 state;
  state = GT_LOAD_FN(Vcall_001649c8_1, GT_LOAD_P(Vtable_001649c8_object, object->ptr_0)->ptr_194)(object, value2, value3);
  if ((state == 0) || ((value2 & 0xff) == ((object->s32_e4 & 3U) >> 1)))
  {
    return;
  }
  object->s32_e4 = ((object->s32_e4 & 0xfffffffdU) | ((value2 & 1) << 1)) | 8;
  FUN_0016490c(object);
  return;
}
