/* GT PSP EBOOT 0x00392f90 - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_00392f90(u32 value, Arg1Object_85c9ef *object2, u32 value3, float fvalue4)
{
  Frame_00392f90 frame;
  s32 state;
  LocalView_p2_b14_00_00392f90_ptr *object_ptr;
  u8 *cursor;
  (void) value;
  if (object2 != 0)
  {
    if (GT_LOAD_P(void, object2->voidptr_0) == 0)
    {
      object_ptr = GT_LOAD_P(void, object2->voidptr_4);
    }
    else
    {
      GT_LOAD_FN(Vcall_00392f90_1, GT_LOAD_P(Vtable_00392f90_obj1, ((LocalView_p2_b14_00_00392f90_obj1 *) GT_LOAD_P(void, object2->voidptr_0))->ptr_0)->ptr_2c)(((LocalView_p2_b14_00_00392f90_obj1 *) GT_LOAD_P(void, object2->voidptr_0)), object2, gt_ptr_from_u32(value3), fvalue4);
      object2->u32_0 = 0;
      object_ptr = GT_LOAD_P(void, object2->voidptr_4);
    }
    if (object_ptr == 0)
    {
      cursor = GT_LOAD_P(void, object2->voidptr_10c);
    }
    else
    {
      GT_LOAD_FN(Vcall_00392f90_1, GT_LOAD_P(Vtable_00392f90_ptr, object_ptr->ptr_0)->ptr_2c)(object_ptr, 0, 0, 0.0f);
      object2->u32_4 = 0;
      cursor = GT_LOAD_P(void, object2->voidptr_10c);
    }
    if ((cursor + (-0xc)) == gen_arru8_00571298)
    {
      cursor = GT_LOAD_P(void, object2->voidptr_108);
    }
    else
    {
      state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
      if (state < 1)
      {
        thunk_FUN_182d_00331254(cursor + (-0xc), frame.slot_1e);
        cursor = GT_LOAD_P(void, object2->voidptr_108);
      }
      else
      {
        cursor = GT_LOAD_P(void, object2->voidptr_108);
      }
    }
    if ((cursor + (-0xc)) == gen_arru8_00571298)
    {
      cursor = GT_LOAD_P(void, object2->voidptr_104);
    }
    else
    {
      state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff);
      if (state < 1)
      {
        thunk_FUN_182d_00331254(cursor + (-0xc), &frame.slot_1f);
        cursor = GT_LOAD_P(void, object2->voidptr_104);
      }
      else
      {
        cursor = GT_LOAD_P(void, object2->voidptr_104);
      }
    }
    if (((cursor + (-0xc)) != gen_arru8_00571298) && ((state = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff), state < 1)))
    {
      thunk_FUN_182d_00331254(cursor + (-0xc), &frame.slot_20);
    }
    FUN_00106fc0(((void *) object2) + 8);
    FUN_00360654(object2);
  }
  return;
}
