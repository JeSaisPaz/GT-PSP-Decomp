/* GT PSP EBOOT 0x001e8e50 - leaf helper */
#include "b07_proj_r2_02.h"
void gen_b07_proj_r2_02_001e8e50(Arg0Object_960eaf *object)
{
  Frame_001e8e50 frame;
  s32 offset;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , gen_tbl_004cba30);
  FUN_001e8798(object);
  FUN_00406850(object->u32_14, object->u32_18, frame.slot_1e);
  offset = object->u32_14;
  if (offset != 0)
  {
    thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)offset), ((object->u32_1c - offset) >> 2) << 2, 4);
  }
  FUN_002579ec(((void *) object) + 0x10);
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_8)) + (-0xc));
  if (aux_ptr != gen_arru32_00570fd0)
  {
    offset = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_8)) + (-4)), 0xffffffff);
    if (offset < 1)
    {
      FUN_0038142c(aux_ptr, &frame.slot_1f);
    }
  }
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-0xc));
  if ((aux_ptr != gen_arru32_00570fd0) && ((offset = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_4)) + (-4)), 0xffffffff), offset < 1)))
  {
    FUN_0038142c(aux_ptr, &frame.slot_20);
  }
  FUN_00360654(object);
  return;
}
