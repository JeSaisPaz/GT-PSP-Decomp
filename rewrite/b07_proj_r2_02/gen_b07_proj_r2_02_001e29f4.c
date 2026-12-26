/* GT PSP EBOOT 0x001e29f4 - leaf helper */
#include "b07_proj_r2_02.h"
u32 gen_b07_proj_r2_02_001e29f4(Arg0Object_5d9932 *object)
{
  Frame_001e29f4 frame;
  s32 *aux_ptr;
  s32 offset;
  u32 *temp_ptr;
  s32 *call_ptr;
  s32 *cursor;
  GT_STORE_P(object->ptr_0 , gen_tbl_004c53b0);
  temp_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1e0)) + (-0xc));
  GT_STORE_P(object->ptr_38 , gen_tbl_004c5608);
  if ((temp_ptr != gen_arru32_00570fd0) && ((offset = FUN_643a_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_1e0)) + (-4)), 0xffffffff), offset < 1)))
  {
    FUN_0038142c(temp_ptr, frame.slot_1f);
  }
  FUN_002579ec(((void *) object) + 0x190);
  FUN_002579ec(((void *) object) + 0x18c);
  FUN_002579ec(((void *) object) + 0x188);
  FUN_002579ec(((void *) object) + 0x184);
  cursor = ((void *) object) + 0x180;
  if (((void *) object) != ((u32 *) ((s32) 0xfffffe98)))
  {
    while (call_ptr = (s32 *) (((u8 *) cursor) + (-12)), cursor != (((void *) object) + 0x168))
    {
      FUN_003fe614(*call_ptr, cursor[-2], &frame.slot_20);
      offset = *call_ptr;
      aux_ptr = (s32 *) (((u8 *) cursor) + (-4));
      cursor = call_ptr;
      if (offset != 0)
      {
        thunk_FUN_deaa_00257c54(gt_ptr_from_u32((u32)offset), (((*aux_ptr) - offset) >> 2) << 2, 4);
      }
    }

  }
  FUN_002579ec((Arg0Object_5d9932 *) (((u8 *) object) + 348));
  FUN_00196fcc(object);
  thunk_FUN_00331254(object, 0x1f0, 4);
  return 0;
}
