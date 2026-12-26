/* GT PSP EBOOT 0x001e09c4 - leaf helper */
#include "p2r9g_b07_00.h"
void p2r9g_p2r9g_b07_00_001e09c4(Arg0Object_538377 *value, Arg1Object_bf8582 *object2, float fvalue3)
{
  Frame_001e09c4 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(frame.slot_14 , (void *) (&frame.slot_2c));
  GT_STORE_P(frame.slot_1c , (void *) gen_arru8_00570fdc);
  frame.slot_18 = 0xffffffff;
  GT_STORE_P(frame.slot_20 , (void *) gen_tbl_004cb778);
  GT_STORE_P(frame.slot_2c , 0);
  frame.slot_28 = 0;
  frame.slot_24 = 0;
  GT_LOAD_FN(Vcall_001e09c4_1, GT_LOAD_P(Vtable_001e09c4_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_20, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), fvalue3);
  aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_1c) + (-0xc));
  GT_STORE_P(frame.slot_20 , (void *) gen_tbl_004c9990);
  if (aux_ptr != gen_arru32_00570fd0)
  {
    state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_1c) + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(aux_ptr, frame.slot_2f);
    }
  }
  value->f32_1e8 = GenBitsF32((u32) GT_LOAD_P(u32, frame.slot_2c)[0]);
  GT_STORE_P(value->ptr_1ec , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_2c)[1]));
  GT_STORE_P(value->ptr_1f0 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_2c)[2]));
  GT_STORE_P(value->ptr_1f4 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_2c)[3]));
  GT_STORE_P(value->ptr_1f8 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_2c)[4]));
  GT_STORE_P(value->ptr_1fc , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_2c)[5]));
  GT_STORE_P(value->ptr_200 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_2c)[6]));
  GT_STORE_P(value->ptr_204 , (void *) ((__INTPTR_TYPE__) GT_LOAD_P(u32, frame.slot_2c)[7]));
  FUN_1eba_001dc0e4(value);
  FUN_56fb_003ecbf0(GT_LOAD_P(u32, frame.slot_2c), frame.slot_28, &frame.slot_30);
  if (GT_LOAD_P(u32, frame.slot_2c) != 0)
  {
    FUN_1eba_00331254(GT_LOAD_P(u32, frame.slot_2c));
  }
  return;
}
