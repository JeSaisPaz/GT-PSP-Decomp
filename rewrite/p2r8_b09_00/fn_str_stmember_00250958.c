/* GT PSP EBOOT 0x00250958 - leaf helper */
#include "p2r8_b09_00.h"
void fn_str_stmember_00250958(void *value, Arg1Object_4eb84d *value2, void *value3, u32 value4)
{
  Frame_00250958 frame;
  LocalView_p2r8_b09_00_00250958_tmp *object_ptr;
  LocalView_p2r8_b09_00_00250958_tmp2 *item_ptr;
  s32 offset;
  object_ptr = FUN_b338_004191ac(value + 0x38, value3);
  if ((value + 0x3c) != object_ptr)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b09_00_00250958_tmp, object_ptr->ptr_14);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab594);
    }
    offset = item_ptr->s32_10;
    item_ptr = GT_LOAD_P(void, value2->voidptr_1c);
    if (value2->s32_1c == 0)
    {
      if (GT_LOAD_P(LocalView_p2r8_b09_00_00250958_tmp2, value2->ptr_18) == 0)
      {
        FUN_00257b7c(gen_str_004ab540);
        item_ptr = 0;
      }
      else
      {
        item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_00250958_tmp2, value2->ptr_18)->voidptr_c);
      }
    }
    object_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00250958_tmp, object_ptr->ptr_14);
    if (object_ptr == 0)
    {
      FUN_70d5_00257b7c(gen_str_004ab594, 0xc);
    }
    FUN_02f4_00253b54(frame.slot_30, ((void *) object_ptr) + 0xc, &value2->ptr_18, ((void *) item_ptr) + offset);
    if (frame.slot_30[0] == 0)
    {
      FUN_00257b7c(gen_str_004ab5e0);
    }
    FUN_0ea4_00252824(frame.slot_30[0], value4);
    FUN_4202_002579ec(frame.slot_30);
  }
  return;
}
