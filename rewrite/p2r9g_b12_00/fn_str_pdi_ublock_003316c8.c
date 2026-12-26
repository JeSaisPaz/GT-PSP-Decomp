/* GT PSP EBOOT 0x003316c8 - leaf helper */
#include "p2r9g_b12_00.h"
u32 fn_str_pdi_ublock_003316c8(Arg0Object_c357f0 *value, Arg1Object_dea905 *object2, s32 value3, Arg3Object_df4d2b *object4)
{
  Frame_003316c8 frame;
  LocalView_p2r9g_b12_00_003316c8_tmp *object_ptr;
  s32 *aux_ptr;
  LocalView_p2r9g_b12_00_003316c8_ptr2 *item_ptr;
  void *temp_ptr;
  s32 count;
  if (object2 == 0)
  {
    object_ptr = (void *) FUN_0033164c(gen_str_004b150c, 1, 0x1000, 0);
    if (((u32) ((__UINTPTR_TYPE__) object_ptr)) < 1)
    {
      return 0;
    }
    GT_STORE_P(frame.slot_30[0] , 0);
    SysMemUserForUser_0xdb83a952_00476950(object_ptr, frame.slot_30);
    FUN_00332018(GT_LOAD_P(Arg1Object_dea905, frame.slot_30[0]), 0, 0x1000);
    GT_STORE_P(((GT_PTR32(void) *) GT_LOAD_P(Arg1Object_dea905, frame.slot_30[0]))[2], (void *) ((void *) object_ptr));
    if (GT_LOAD_P(Arg1Object_dea905, frame.slot_30[0]) == 0)
    {
      return 0;
    }
    object_ptr = (void *) GT_LOAD_P(Arg1Object_dea905, value->ptr_16c);
    GT_STORE_P(GT_LOAD_P(Arg1Object_dea905, frame.slot_30[0])->ptr_0 , (void *) object_ptr);
    if (object_ptr == 0)
    {
      GT_STORE_P(value->ptr_168 , (void *) GT_LOAD_P(Arg1Object_dea905, frame.slot_30[0]));
    }
    else
    {
      GT_STORE_P(object_ptr->ptr_4 , (void *) GT_LOAD_P(Arg1Object_dea905, frame.slot_30[0]));
    }
    GT_STORE_P(value->ptr_16c , (void *) GT_LOAD_P(Arg1Object_dea905, frame.slot_30[0]));
    object2 = (void *) GT_LOAD_P(Arg1Object_dea905, frame.slot_30[0]);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003316c8_tmp, object2->ptr_c);
  count = ((s32) ((__INTPTR_TYPE__) object_ptr)) - value3;
  if (object_ptr == ((void *) ((__INTPTR_TYPE__) 0x154)))
  {
    object_ptr = (LocalView_p2r9g_b12_00_003316c8_tmp *) ((__INTPTR_TYPE__) fn_str_pdi_ublock_003316c8(value, (Arg1Object_dea905 *) GT_LOAD_P(LocalView_p2r9g_b12_00_003316c8_tmp, object2->ptr_4), 0, ((void *) object2) + 0xff4));
    count = count + (-1);
    if (object_ptr == 0)
    {
      return 0;
    }
  }
  else
  {
    GT_STORE_P(object2->ptr_c , (void *) (((void *) object_ptr) + 1));
  }
  if (0 < count)
  {
    item_ptr = (LocalView_p2r9g_b12_00_003316c8_ptr2 *) ((((u8 *) (((void *) object2) + ((value3 * 3) * 4))) + 16) + ((count * 3) * 4));
    do
    {
      aux_ptr = ((void *) item_ptr) + (-12);
      item_ptr->s32_4 = ((u32 *) item_ptr)[-2];
      item_ptr->s32_8 = ((u32 *) item_ptr)[-1];
      item_ptr->s32_0 = ((u32 *) item_ptr)[-3];
      item_ptr = (void *) aux_ptr;
    }
    while (((void *) (((u8 *) (((void *) object2) + ((value3 * 3) * 4))) + 16)) != aux_ptr);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b12_00_003316c8_tmp, object4->ptr_0);
  temp_ptr = (void *) GT_LOAD_P(void, object4->voidptr_4);
  ((u32 *) object2)[(value3 * 3) + 6] = object4->s32_8;
  GT_STORE_P(((GT_PTR32(void) *) object2)[(value3 * 3) + 4], (void *) ((void *) object_ptr));
  GT_STORE_P(((GT_PTR32(void) *) object2)[(value3 * 3) + 5], (void *) temp_ptr);
  return 1;
}
