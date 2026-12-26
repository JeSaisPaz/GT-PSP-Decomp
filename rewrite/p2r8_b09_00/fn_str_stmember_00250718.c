/* GT PSP EBOOT 0x00250718 - leaf helper */
#include "p2r8_b09_00.h"
void fn_str_stmember_00250718(Arg0Object_8a331d *value, Arg1Object_58b09d *value2)
{
  Frame_00250718 frame;
  LocalView_p2r8_b09_00_00250718_tmp *object_ptr;
  s32 offset;
  s32 delta;
  LocalView_p2r8_b09_00_00250718_tmp4 *item_ptr;
  s32 result;
  item_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00250718_tmp4, value->ptr_44);
  if (((void *) item_ptr) != (((void *) value) + 0x3c))
  {
    do
    {
      object_ptr = GT_LOAD_P(void, item_ptr->voidptr_14);
      if (object_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ab594);
      }
      offset = object_ptr->s32_10;
      object_ptr = GT_LOAD_P(void, value2->voidptr_1c);
      if (value2->s32_1c == 0)
      {
        if (GT_LOAD_P(LocalView_p2r8_b09_00_00250718_tmp, value2->ptr_18) == 0)
        {
          FUN_00257b7c(gen_str_004ab540);
          object_ptr = 0;
        }
        else
        {
          object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_00250718_tmp, value2->ptr_18)->voidptr_c);
        }
      }
      delta = item_ptr->s32_14;
      if (delta == 0)
      {
        FUN_70d5_00257b7c(gen_str_004ab594, 0xc);
      }
      FUN_00253b54(frame.slot_40, delta + 0xc, &value2->ptr_18, ((void *) object_ptr) + offset);
      result = frame.slot_40[0];
      if (frame.slot_40[0] == 0)
      {
        FUN_00257b7c(gen_str_004ab5e0);
      }
      FUN_00252974(result);
      FUN_4202_002579ec(frame.slot_40);
      item_ptr = thunk_FUN_0035b100(item_ptr);
    }
    while (((void *) item_ptr) != (((void *) value) + 0x3c));
  }
  return;
}
