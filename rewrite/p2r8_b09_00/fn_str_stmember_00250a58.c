/* GT PSP EBOOT 0x00250a58 - leaf helper */
#include "p2r8_b09_00.h"
u8 *fn_str_stmember_00250a58(u8 *object, void *value2, Arg2Object_bcbc7b *value3, void *value4)
{
  Frame_00250a58 frame;
  LocalView_p2r8_b09_00_00250a58_tmp *object_ptr;
  LocalView_p2r8_b09_00_00250a58_tmp2 *item_ptr;
  s32 offset;
  FUN_00272aa0(object);
  object_ptr = FUN_b338_004191ac(value2 + 0x38, value4);
  if ((value2 + 0x3c) != object_ptr)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b09_00_00250a58_tmp, object_ptr->ptr_14);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab594);
    }
    offset = item_ptr->s32_10;
    item_ptr = GT_LOAD_P(void, value3->voidptr_1c);
    if (value3->s32_1c == 0)
    {
      if (GT_LOAD_P(LocalView_p2r8_b09_00_00250a58_tmp2, value3->ptr_18) == 0)
      {
        FUN_00257b7c(gen_str_004ab540);
        item_ptr = 0;
      }
      else
      {
        item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_00250a58_tmp2, value3->ptr_18)->voidptr_c);
      }
    }
    object_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00250a58_tmp, object_ptr->ptr_14);
    if (object_ptr == 0)
    {
      FUN_70d5_00257b7c(gen_str_004ab594, 0xc);
    }
    FUN_02f4_00253b54(frame.slot_30, ((void *) object_ptr) + 0xc, &value3->ptr_18, ((void *) item_ptr) + offset);
    if (((void *) object) != frame.slot_30)
    {
      FUN_8cdc_00257ad8(object, frame.slot_30[0]);
    }
    FUN_002579ec(frame.slot_30);
  }
  return object;
}
