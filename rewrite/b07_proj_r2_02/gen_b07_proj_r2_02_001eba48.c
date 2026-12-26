/* GT PSP EBOOT 0x001eba48 - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001eba48(Arg0Object_cb2231 *object)
{
  Frame_001eba48 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004bb080);
  GT_STORE_P(object->ptr_38 , gen_tbl_004bb2bc);
  FUN_002579ec(((void *) object) + 0x244);
  FUN_002579ec(((void *) object) + 0x240);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_23c)) + (-0xc));
  if (aux_ptr != gen_arru32_00570fd0)
  {
    state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_23c)) + (-4)), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(aux_ptr, frame.slot_1f);
    }
  }
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_238)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_238)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_20);
  }
  return FUN_001de430(object);
}
