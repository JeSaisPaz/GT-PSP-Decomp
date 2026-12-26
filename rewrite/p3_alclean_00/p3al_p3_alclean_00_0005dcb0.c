/* GT PSP EBOOT 0x0005dcb0 - leaf helper */
#include "p3_alclean_00.h"
s32 p3al_p3_alclean_00_0005dcb0(Arg0Object_87f004 *object, u8 *object2, u32 value3_word, u32 value4_word, u32 value5_word, u32 value6_word)
{
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  u8 value5 = (u8) value5_word;
  u8 value6 = (u8) value6_word;
  Frame_0005dcb0 frame;
  u8 result;
  void *aux_ptr;
  u32 call_result;
  u32 word;
  u32 out_value;
  LocalView_p3_alclean_00_0005dcb0_tmp5 *object_ptr;
  LocalView_p3_alclean_00_0005dcb0_tmp6 *item_ptr;
  s32 state;
  s32 status;
  state = GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)->s32_3fd4;
  if (state == 0)
  {
    GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)->s32_3fd4 = 1;
  }
  status = 1;
  if (state == 0)
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)->voidptr_5ac);
    FUN_888e_000d25dc(frame.slot_40);
    if (value3 == '\0')
    {
      if (object2 == 0)
      {
        object2 = ((void *) object_ptr) + 0xc;
      }
    }
    else
    {
      aux_ptr = FUN_0005ae70(object);
      aux_ptr = FUN_0008d5c8(aux_ptr);
      FUN_0008c478(aux_ptr, frame.slot_40);
      object2 = frame.slot_40;
    }
    if (value6 == '\0')
    {
      FUN_000d376c(object_ptr, 1);
      FUN_003183e4(0xffffffff, 0xffffffff);
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0);
    }
    else
    {
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0);
    }
    FUN_0008f65c(((void *) item_ptr) + 0x600);
    GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)->s8_3fd8 = value3;
    GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)->s8_3fd9 = value4;
    GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)->s8_3fda = value5;
    if (value5 == '\0')
    {
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0);
      if ((item_ptr->s8_5a9 != '\0') || (item_ptr->s8_5aa == '\0'))
      {
        FUN_00114298(((void *) item_ptr) + 0x5cc, value3, value4, 0);
        item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0);
      }
    }
    else
    {
      FUN_00114298((LocalView_p3_alclean_00_NestedView_0005dcb0_1 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)) + 0x5cc), 0, 1, 1);
      FUN_00113ab0((LocalView_p3_alclean_00_NestedView_0005dcb0_1 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)) + 0x5cc));
      item_ptr = GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0);
    }
    aux_ptr = FUN_000d2358(object2);
    call_result = FUN_000d0c9c(object2);
    FUN_00114170(((void *) item_ptr) + 0x5cc, aux_ptr, call_result);
    status = FUN_000d0c9c(object2);
    if (status == 0)
    {
      word = 2;
      if (value3 == '\0')
      {
        word = (u32) (value5 == '\0');
      }
      GT_LOAD_P(LocalView_p3_alclean_00_NestedView_0005dcb0_2, GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)->ptr_5b8)->u32_1c = word;
    }
    else
    {
      *((u32 *) ((GT_LOAD_P(u8, *((GT_PTR32(u8) *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)) + 0x5b8)))) + 0x1c)) = 0;
    }
    result = FUN_000d0c9c(object2);
    object_ptr->u8_624 = result;
    if ((value5 != '\0') || ((aux_ptr = (void *) 1, (value3 == '\0') && ((aux_ptr = 0, value4 != '\0')))))
    {
      aux_ptr = (void *) 1;
    }
    if (((*((s8 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)) + 0x5a9))) != '\0') || ((status = 1, (*((s8 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)) + 0x5aa))) == '\0')))
    {
      status = FUN_000d38ec(object_ptr, object2, aux_ptr);
    }
    FUN_000d376c(object_ptr, 0);
    FUN_000d3744(object_ptr, 0);
    FUN_000d2910(object_ptr, 0, 0);
    if ((*((s32 *) (((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)) + 0x3f9c))) != 0)
    {
      FUN_0010b878(gt_ptr_from_u32(*((u32 *) (((u8 *) gt_ptr_from_u32(*((u32 *) (((u8 *) object) + 0x0)))) + 0x3f9c))));
    }
    aux_ptr = FUN_000c7fd4();
    call_result = FUN_0005adbc(object);
    out_value = FUN_0005add4(object);
    FUN_000c7958(aux_ptr, call_result, out_value);
    aux_ptr = FUN_000c6548();
    call_result = FUN_000d64b0(object_ptr);
    out_value = FUN_0005adbc(object);
    FUN_000c62b0(aux_ptr, call_result, out_value);
    aux_ptr = FUN_00112474();
    FUN_00112188(aux_ptr, object_ptr->u32_61c);
    aux_ptr = FUN_000c3f64();
    FUN_000c55c4(aux_ptr, object_ptr->u32_61c, object2);
    if (status != 0)
    {
      *(((u8 *) GT_LOAD_P(LocalView_p3_alclean_00_0005dcb0_tmp6, object->ptr_0)) + 0x5a9) = 0;
    }
    FUN_000d1cf0(frame.slot_40);
  }
  return status;
}
