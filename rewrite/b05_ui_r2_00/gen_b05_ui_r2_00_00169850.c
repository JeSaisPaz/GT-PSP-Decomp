/* GT PSP EBOOT 0x00169850 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00169850(Arg0Object_ead1fb *object, s32 value2)
{
  LocalView_b05_ui_r2_00_00169850_tmp *object_ptr;
  LocalView_b05_ui_r2_00_00169850_tmp2 *item_ptr;
  u32 word;
  word = object->s32_e0;
  if ((word & 0x1000) != 0)
  {
    object_ptr = FUN_91c7_00161ce0(object);
    word = (word & 0xfffffff0) | (object_ptr->u32_e0 & 0xf);
    object->s32_e0 = word;
  }
  object->s32_e0 = word & 0xffff7fff;
  object->s32_e4 = object->s32_e4 & 0xffffff3f;
  object_ptr = FUN_91c7_00164c38(object);
  if (value2 != 0)
  {
    if ((object_ptr == 0) && ((word & 0x80000) == 0))
    {
      item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00169850_tmp2, object->ptr_d0);
    }
    else
      if (object->s32_8c == 0)
    {
      item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00169850_tmp2, object->ptr_d0);
    }
    else
    {
      FUN_001b4980(((void *) object) + 0x84);
      for (item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00169850_tmp2, object->ptr_90); item_ptr != 0; item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00169850_tmp2, item_ptr->ptr_54))
      {
        FUN_0020b514(item_ptr, value2);
      }

      FUN_001b47b8(((void *) object) + 0x84);
      item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00169850_tmp2, object->ptr_d0);
    }
    if (item_ptr != 0)
    {
      FUN_0016972c(item_ptr, value2, object);
    }
  }
  if ((object_ptr == 0) && ((object->s32_e0 & 0x80000U) == 0))
  {
    return;
  }
  GT_LOAD_FN(Vcall_00169850_1, GT_LOAD_P(Vtable_00169850_object, object->ptr_0)->ptr_224)(object, value2);
  return;
}
