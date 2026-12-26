/* GT PSP EBOOT 0x00250830 - leaf helper */
#include "p2r8_b09_00.h"
u32 *fn_str_stmember_00250830(u32 *object, void *value2, Arg2Object_c372d3 *value3, void *value4)
{
  Frame_00250830 frame;
  LocalView_p2r8_b09_00_00250830_tmp *object_ptr;
  LocalView_p2r8_b09_00_00250830_tmp2 *item_ptr;
  s32 offset;
  FUN_00272aa0(object);
  object_ptr = FUN_b338_004191ac(value2 + 0x38, value4);
  if (object_ptr != (value2 + 0x3c))
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b09_00_00250830_tmp, object_ptr->ptr_14);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab594);
    }
    offset = item_ptr->s32_10;
    item_ptr = GT_LOAD_P(void, value3->voidptr_1c);
    if (value3->s32_1c == 0)
    {
      if (GT_LOAD_P(LocalView_p2r8_b09_00_00250830_tmp2, value3->ptr_18) == 0)
      {
        FUN_00257b7c(gen_str_004ab540);
        item_ptr = 0;
      }
      else
      {
        item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_00250830_tmp2, value3->ptr_18)->voidptr_c);
      }
    }
    object_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00250830_tmp, object_ptr->ptr_14);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab594);
    }
    FUN_02f4_00253b54(&frame.slot_30, ((void *) object_ptr) + 0xc, &value3->ptr_18, ((void *) item_ptr) + offset);
    if (frame.slot_30 == 0)
    {
      FUN_00257b7c(gen_str_004ab5e0);
    }
    FUN_00252884(frame.slot_2c, frame.slot_30);
    if (object != frame.slot_2c)
    {
      FUN_8cdc_00257ad8(object, frame.slot_2c[0]);
    }
    FUN_002579ec(frame.slot_2c);
    FUN_4202_002579ec(&frame.slot_30);
  }
  return object;
}
