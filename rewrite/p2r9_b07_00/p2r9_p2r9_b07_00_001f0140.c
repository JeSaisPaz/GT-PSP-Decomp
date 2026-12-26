/* GT PSP EBOOT 0x001f0140 - leaf helper */
#include "p2r9_b07_00.h"
u32 p2r9_p2r9_b07_00_001f0140(Arg0Object_7e212f *object)
{
  u8 *object_bytes = (u8 *) object;
  Frame_001f0140 frame;
  s32 state;
  u8 *cursor;
  u32 *aux_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c4288);
  GT_STORE_P(object->ptr_38 , (void *) gen_tbl_004c44c4);
  FUN_002579ec(((void *) object) + 0x268);
  FUN_002579ec(((void *) object) + 0x264);
  FUN_002579ec(((void *) object) + 0x260);
  FUN_002579ec(((void *) object) + 0x25c);
  FUN_002579ec(((void *) object) + 0x258);
  FUN_002579ec(((void *) object) + 0x254);
  FUN_002579ec((Arg0Object_7e212f *) (object_bytes + 592));
  FUN_002579ec((Arg0Object_7e212f *) (object_bytes + 588));
  aux_ptr = (void *) (((u8 *) GT_LOAD_P(void, object->voidptr_248)) + (-0xc));
  if (aux_ptr == gen_arru32_00570fd0)
  {
    cursor = GT_LOAD_P(void, object->voidptr_244);
  }
  else
  {
    if (gt_gen_xadd_0035c804((void *) (((u8 *) GT_LOAD_P(void, object->voidptr_248)) + (-4)), 0xffffffff) < 1)
    {
      FUN_0038142c(aux_ptr, frame.slot_19);
      cursor = GT_LOAD_P(void, object->voidptr_244);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->voidptr_244);
    }
  }
  if ((cursor + (-0xc)) == gen_arru8_00570fd0)
  {
    cursor = GT_LOAD_P(void, object->voidptr_240);
  }
  else
  {
    state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(cursor + (-0xc), &frame.slot_1a);
      cursor = GT_LOAD_P(void, object->voidptr_240);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->voidptr_240);
    }
  }
  if ((cursor + (-0xc)) == gen_arru8_00570fd0)
  {
    cursor = GT_LOAD_P(void, object->voidptr_23c);
  }
  else
  {
    state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(cursor + (-0xc), &frame.slot_1b);
      cursor = GT_LOAD_P(void, object->voidptr_23c);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->voidptr_23c);
    }
  }
  if ((cursor + (-0xc)) == gen_arru8_00570fd0)
  {
    cursor = GT_LOAD_P(void, object->voidptr_238);
  }
  else
  {
    state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(cursor + (-0xc), &frame.slot_1c);
      cursor = GT_LOAD_P(void, object->voidptr_238);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->voidptr_238);
    }
  }
  if ((cursor + (-0xc)) == gen_arru8_00570fd0)
  {
    cursor = GT_LOAD_P(void, object->voidptr_234);
  }
  else
  {
    state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(cursor + (-0xc), &frame.slot_1d);
      cursor = GT_LOAD_P(void, object->voidptr_234);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->voidptr_234);
    }
  }
  if ((cursor + (-0xc)) == gen_arru8_00570fd0)
  {
    cursor = GT_LOAD_P(void, object->voidptr_230);
  }
  else
  {
    state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(cursor + (-0xc), &frame.slot_1e);
      cursor = GT_LOAD_P(void, object->voidptr_230);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->voidptr_230);
    }
  }
  if ((cursor + (-0xc)) == gen_arru8_00570fd0)
  {
    cursor = GT_LOAD_P(void, object->voidptr_22c);
  }
  else
  {
    state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
    if (state < 1)
    {
      FUN_0038142c(cursor + (-0xc), &frame.slot_1f);
      cursor = GT_LOAD_P(void, object->voidptr_22c);
    }
    else
    {
      cursor = GT_LOAD_P(void, object->voidptr_22c);
    }
  }
  if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(cursor + (-0xc), &frame.slot_20);
  }
  FUN_001de430(object);
  return thunk_FUN_2d65_00257c54(object, 0x280, 4);
}
