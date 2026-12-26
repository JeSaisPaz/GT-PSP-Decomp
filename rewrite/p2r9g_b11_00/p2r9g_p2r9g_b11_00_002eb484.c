/* GT PSP EBOOT 0x002eb484 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002eb484(Arg0Object_52f197 *value, u32 value2, Arg2Object_74c152 *value3, u32 value4)
{
  u8 word;
  u32 data_word;
  LocalView_p2r9g_b11_00_002eb484_tmp2 *object_ptr;
  LocalView_p2r9g_b11_00_002eb484_tmp3 *item_ptr;
  LocalView_p2r9g_b11_00_002eb484_tmp4 *node_ptr;
  s32 offset;
  object_ptr = GT_LOAD_P(void, gen_ptr_0053df80);
  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002eb484_tmp4, value->ptr_1c);
  switch (value2)
  {
    case 0:
      if (value3->s32_18 == 2)
    {
      object_ptr = GT_LOAD_P(void, gen_ptr_0053df80) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x6c);
      object_ptr->u32_14 = value3->u32_24;
      object_ptr->u32_4 = object_ptr->u32_4 | 0x10;
      node_ptr = GT_LOAD_P(void, gen_ptr_0053df80) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x6c);
      node_ptr->u32_8 = 1;
      node_ptr->u32_4 = node_ptr->u32_4 | 2;
    }
    else
    {
      node_ptr = (LocalView_p2r9g_b11_00_002eb484_tmp4 *) ((__INTPTR_TYPE__) (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x6c));
      item_ptr = (LocalView_p2r9g_b11_00_002eb484_tmp3 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_0053df80)))));
      offset = value3->s32_2c;
      object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_00_002eb484_tmp2, value3->ptr_48)->voidptr_8);
      item_ptr->u32_4 = item_ptr->u32_4 | 4;
      GT_STORE_P(item_ptr->ptr_c , (void *) (((void *) object_ptr) + offset));
      object_ptr = (LocalView_p2r9g_b11_00_002eb484_tmp2 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_0053df80)))));
      object_ptr->u32_10 = value3->u32_44;
      object_ptr->u32_4 = object_ptr->u32_4 | 8;
      object_ptr = (LocalView_p2r9g_b11_00_002eb484_tmp2 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_0053df80)))));
      object_ptr->u32_30 = 0;
      object_ptr->u32_4 = object_ptr->u32_4 | 0x800;
      object_ptr = (LocalView_p2r9g_b11_00_002eb484_tmp2 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_0053df80)))));
      object_ptr->u32_34 = 0;
      object_ptr->u32_4 = object_ptr->u32_4 | 0x1000;
      node_ptr = (LocalView_p2r9g_b11_00_002eb484_tmp4 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) node_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, gen_ptr_0053df80)))));
      node_ptr->u32_8 = 0;
      node_ptr->u32_4 = node_ptr->u32_4 | 2;
    }
      value->u8_5 = 1;
      word = (value->u8_4 & 0xef) | 2;
      goto label_1;

    case 2:
      node_ptr = GT_LOAD_P(void, gen_ptr_0053df80) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x6c);
      node_ptr->u32_8 = 2;
      node_ptr->u32_4 = node_ptr->u32_4 | 2;
      break;

    case 3:
      node_ptr = GT_LOAD_P(void, gen_ptr_0053df80) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x6c);
      node_ptr->u32_8 = 3;
      node_ptr->u32_4 = node_ptr->u32_4 | 2;
      value->u8_5 = 1;
      word = value->u8_4 & 0xfd;
      label_1:
    value->u8_4 = word;

      break;

    case 4:
      FUN_002eb1d0(value, value3);
      return;

    case 5:
      *((s16 *) (((u8 *) gen_arrs16_0053deb4) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 2))) = (s16) ((__INTPTR_TYPE__) value3);
      object_ptr = (LocalView_p2r9g_b11_00_002eb484_tmp2 *) (((u8 *) object_ptr) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x6c));
      GT_STORE_P(object_ptr->ptr_2c , (void *) value3);
      data_word = object_ptr->u32_4 | 0x400;
      goto label_2;

    case 6:
      node_ptr = GT_LOAD_P(void, gen_ptr_0053df80) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x6c);
      GT_STORE_P(node_ptr->ptr_18 , (void *) value3);
      node_ptr->u32_4 = node_ptr->u32_4 | 0x20;
      value->u8_5 = 1;
      break;

    case 7:
      object_ptr = GT_LOAD_P(void, gen_ptr_0053df80) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x6c);
      GT_STORE_P(object_ptr->ptr_30 , (void *) ((void *) value3));
      object_ptr->u32_4 = object_ptr->u32_4 | 0x800;
      object_ptr = GT_LOAD_P(void, gen_ptr_0053df80) + (((s32) ((__INTPTR_TYPE__) node_ptr)) * 0x6c);
      object_ptr->u32_34 = value4;
      data_word = object_ptr->u32_4 | 0x1000;
      label_2:
    object_ptr->u32_4 = data_word;


  }

  return;
}
/* gt-local-literal: compiler-generated switch jump table */
