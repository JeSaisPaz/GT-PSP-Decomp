/* GT PSP EBOOT 0x0017eea8 - leaf helper */
#include "p2r2_b05_00.h"
void gen_p2r2_b05_00_0017eea8(Arg0Object_3bcd9c *object)
{
  Frame_0017eea8 frame;
  void *aux_ptr;
  u32 *temp_ptr;
  s32 state;
  FUN_00167df8(object);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c8ab8);
  GT_STORE_P(object->ptr_38 , gen_tbl_004c8cf4);
  fn_str_iwataset_1_00180824(((void *) object) + 0xf0);
  temp_ptr = (void *) (&object->voidptr_1e4);
  GT_STORE_P(object->ptr_1e0 , gen_arru8_00570fdc);
  GT_STORE_P(object->ptr_1e4 , temp_ptr);
  GT_STORE_P(object->ptr_1e8 , temp_ptr);
  GT_STORE_P(frame.slot_2c[0] , gen_arru8_00570fdc);
  aux_ptr = FUN_00257c20(0xc, 4);
  if (((void *) (((u8 *) aux_ptr) + 8)) != 0)
  {
    FUN_b3b3_00384f44((void *) (((u8 *) aux_ptr) + 8), frame.slot_2c);
  }
  FUN_00358078(aux_ptr, temp_ptr);
  temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_2c[0]) + (-0xc));
  if ((temp_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c[0]) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(temp_ptr, frame.slot_30);
  }
  object->u32_1ec = 1;
  object->u32_1f0 = 0;
  FUN_00272aa0(((void *) object) + 0x1f4);
  FUN_00272aa0(((void *) object) + 0x1f8);
  object->f32_200 = GenBitsF32((u32) 0x3f800000);
  object->u8_1fc = 0;
  object->u8_204 = 0;
  object->u8_205 = 0;
  object->u8_206 = 0;
  object->u32_208 = 0;
  object->u32_20c = 0;
  object->u32_210 = 0;
  object->u32_214 = 0;
  object->u32_218 = 0;
  object->u32_21c = 0;
  object->u32_224 = 0;
  object->u32_220 = 0;
  object->u32_230 = 0;
  object->u32_22c = 0;
  object->u32_228 = 0;
  object->f32_238 = GenBitsF32((u32) 0x41200000);
  object->u32_23c = 0;
  object->u32_234 = 0;
  object->u8_1b4 = 1;
  object->u8_128 = 0;
  object->u8_126 = 0;
  object->u8_127 = 0;
  return;
}
