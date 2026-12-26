/* GT PSP EBOOT 0x001de660 - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001de660(Arg0Object_c33b7b *object)
{
  Frame_001de660 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004b84e0);
  GT_STORE_P(object->ptr_38 , gen_tbl_004b871c);
  FUN_002579ec(((void *) object) + 0x220);
  FUN_002579ec(((void *) object) + 0x21c);
  FUN_002579ec(((void *) object) + 0x218);
  FUN_002579ec(((void *) object) + 0x214);
  FUN_002579ec(((void *) object) + 0x210);
  FUN_002579ec(((void *) object) + 0x20c);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1ac)) + (-0xc));
  if (aux_ptr != gen_arru32_00570fd0)
  {
    state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1ac)) + (-4)), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(aux_ptr, frame.slot_1e);
    }
  }
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1a8)) + (-0xc));
  if (aux_ptr != gen_arru32_00570fd0)
  {
    state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1a8)) + (-4)), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(aux_ptr, &frame.slot_1f);
    }
  }
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1a4)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1a4)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_20);
  }
  FUN_00204b2c(object);
  thunk_FUN_00331254(object, 0x230, 4);
  return 0;
}
