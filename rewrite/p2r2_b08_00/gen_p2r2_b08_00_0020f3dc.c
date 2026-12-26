/* GT PSP EBOOT 0x0020f3dc - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_0020f3dc(Arg0Object_4fff2a *object)
{
  s32 state;
  FUN_00330888(((void *) object) + 0x10);
  GT_LOAD_FN(Vcall_0020f3dc_1, GT_LOAD_P(Vtable_0020f3dc_object, object->ptr_0)->ptr_18)(object);
  state = object->s32_78;
  FUN_00330b24(((void *) object) + 0x10);
  if (state == 0)
  {
    return;
  }
  FUN_00351af8(0, state, 3, 0x200);
  FUN_003518f8(0, 9, 9);
  FUN_00351820(gt_fpu_from_bits(0x3f800000), gt_fpu_from_bits(0x3f800000));
  FUN_003530e4(0x8000);
  FUN_003517e0(gt_fpu_from_bits(0), gt_fpu_from_bits(0));
  FUN_00351aac(9, 0);
  FUN_00351aac(5, 1);
  FUN_00351aac(6, 1);
  FUN_00351aac(8, 0);
  FUN_00351aac(3, 1);
  FUN_00351aac(4, 1);
  FUN_00354874(2);
  FUN_00350fb8(0x6d);
  FUN_00351b90();
  return;
}
