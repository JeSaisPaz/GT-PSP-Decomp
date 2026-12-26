/* GT PSP EBOOT 0x0024d4dc - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_0024d4dc(Arg0Object_3903b9 *object)
{
  s32 state;
  object->u8_5c = 1;
  FUN_00324c74(((void *) object) + 0x30);
  FUN_0032a224(GT_LOAD_P(u32, object->ptr_2c));
  FUN_0032a28c(GT_LOAD_P(u32, object->ptr_2c));
  if (object->s32_28 == 0)
  {
    state = object->s32_c;
  }
  else
  {
    FUN_5ca4_00331254(object->s32_28);
    state = object->s32_c;
  }
  if (state == 0)
  {
    state = object->s32_10;
  }
  else
  {
    FUN_5ca4_00331254(object->s32_c);
    state = object->s32_10;
  }
  if (state != 0)
  {
    FUN_5ca4_00331254(object->s32_10);
  }
  FUN_003304e0(gen_arru8_004f2d34);
  if (object->s32_0 == 0)
  {
    state = object->s32_4;
  }
  else
  {
    sceFontClose_00476c80();
    object->s32_0 = 0;
    state = object->s32_4;
  }
  if (state != 0)
  {
    sceFontClose_00476c80();
    object->s32_4 = 0;
  }
  FUN_0033057c(gen_arru8_004f2d34);
  return;
}
