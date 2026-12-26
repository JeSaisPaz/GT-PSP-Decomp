/* GT PSP EBOOT 0x001c1000 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c1000(Arg0Object_fd1cd3 *object, u32 value2)
{
  LocalView_b07_proj_r2_00_001c1000_tmp *object_ptr;
  s32 result;
  FUN_001aceac(object, value2);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c9190);
  object->u32_180 = 0xffffffff;
  object->u32_184 = 2;
  FUN_002f74b4(((void *) object) + 0x188);
  object->u32_25c = 0;
  object_ptr = (LocalView_b07_proj_r2_00_001c1000_tmp *) GT_LOAD_P(void, gen_ptr_004f28e8);
  result = gt_fpu_trunc_w(gen_s32_004da764);
  *((float *) (((u8 *) GT_LOAD_P(void, gen_ptr_004f28e8)) + 0xc)) = gt_fpu_cvt_s_w(gt_fpu_trunc_w(gen_s32_004da760));
  object_ptr->f32_8 = gt_fpu_cvt_s_w(result);
  return;
}
