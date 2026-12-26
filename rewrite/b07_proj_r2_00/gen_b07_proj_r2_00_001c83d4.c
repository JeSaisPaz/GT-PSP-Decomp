/* GT PSP EBOOT 0x001c83d4 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c83d4(Arg0Object_765f30 *object)
{
  Frame_001c83d4 frame;
  s32 state;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004cb240);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_14)) + (-0xc));
  if (aux_ptr != gen_arru32_00570fd0)
  {
    state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_14)) + (-4)), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(aux_ptr, frame.slot_1e);
    }
  }
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_10)) + (-0xc));
  if (aux_ptr != gen_arru32_00570fd0)
  {
    state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_10)) + (-4)), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(aux_ptr, &frame.slot_1f);
    }
  }
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_c)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_c)) + (-4)), 0xffffffff), state < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_20);
  }
  FUN_00257b5c(object);
  thunk_FUN_00331254(object, 0x18, 4);
  return;
}
