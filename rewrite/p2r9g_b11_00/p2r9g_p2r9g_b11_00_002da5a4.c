/* GT PSP EBOOT 0x002da5a4 - leaf helper */
#include "p2r9g_b11_00.h"
#include "../include/gt_fpu.h"
void p2r9g_p2r9g_b11_00_002da5a4(float fvalue)
{
  u8 word;
  u8 value;
  s16 state;
  void *aux_ptr;
  FnPtr_002da5a4_ptr status;
  LocalView_p2r9g_b11_00_002da5a4_tmp2 *object_ptr;
  LocalView_p2r9g_b11_00_002da5a4_tmp3 *item_ptr;
  LocalView_p2r9g_b11_00_002da5a4_ptr2 *node_ptr;
  LocalView_p2r9g_b11_00_002da5a4_ptr2 *record_ptr;
  LocalView_p2r9g_b11_00_002da5a4_tmp4 *owner_ptr;
  u32 data_word;
  LocalView_p2r9g_b11_00_002da5a4_ptr4 *target_ptr;
  float value_f;
  float scale_f;
  s32 buffer[4];
  FUN_002e7808();
  owner_ptr = (LocalView_p2r9g_b11_00_002da5a4_tmp4 *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((gen_data_0053c69c * 4) + 0xfU) & 0xfffffff0) - (u8 *) buffer)));
  target_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) owner_ptr) + (u32) (__UINTPTR_TYPE__) buffer));
  node_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) owner_ptr) + (u32) (__UINTPTR_TYPE__) buffer));
  record_ptr = ((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) owner_ptr) + (u32) (__UINTPTR_TYPE__) buffer));
  aux_ptr = (void *) FUN_002da268(((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) owner_ptr) + (u32) (__UINTPTR_TYPE__) buffer)));
  value = aux_ptr != 0;
  FUN_002e782c();
  if (value)
  {
    item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (((void *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((void *) owner_ptr) + (u32) (__UINTPTR_TYPE__) buffer)))));
    owner_ptr = aux_ptr;
    while (1)
    {
      owner_ptr = ((void *) owner_ptr) + (-1);
      node_ptr = (LocalView_p2r9g_b11_00_002da5a4_ptr2 *) (((u8 *) node_ptr) + 4);
      if ((0.0f < item_ptr->f32_34) && (('\0' < item_ptr->s8_e9) || ((item_ptr->u8_8f & 4) == 0)))
      {
        FUN_002e7808();
        value_f = GenAddF(item_ptr->f32_30, fvalue);
        item_ptr->f32_30 = (value_f);
        scale_f = GenDivF(value_f, item_ptr->f32_34);
        if (item_ptr->f32_34 <= value_f)
        {
          item_ptr->f32_30 = GenBitsF32((u32) 0);
          item_ptr->u32_34 = gt_fpu_bits(GenBitsF32((u32) 0));
          scale_f = gen_data_004b2074;
        }
        item_ptr->s16_2a = ((u16) item_ptr->s16_2e) + ((s16) gt_fpu_trunc_w(GenMulF(scale_f, (float) (((s32) item_ptr->s16_2c) - ((s32) ((u16) item_ptr->s16_2e))))));
        FUN_002d9f88(item_ptr, 0);
        FUN_002e782c();
      }
      if (owner_ptr == 0)
        break;
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002da5a4_tmp3, node_ptr->ptr_0);
    }

  }
  FUN_002e7808();
  if (value)
  {
    owner_ptr = aux_ptr;
    do
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002da5a4_tmp3, record_ptr->ptr_0);
      owner_ptr = (LocalView_p2r9g_b11_00_002da5a4_tmp4 *) (((u8 *) owner_ptr) + (-1));
      record_ptr = (LocalView_p2r9g_b11_00_002da5a4_ptr2 *) (((u8 *) record_ptr) + 4);
      FUN_002d4db4((LocalView_p2r9g_b11_00_002da5a4_tmp3 *) (((u8 *) item_ptr) + 0x70), (LocalView_p2r9g_b11_00_002da5a4_tmp3 *) (((u8 *) item_ptr) + 0x56));
      item_ptr->u8_8e = item_ptr->u8_8c;
      item_ptr->u8_8f = item_ptr->u8_8d;
      item_ptr->u32_fc = item_ptr->u32_f8;
      item_ptr->u32_f8 = 0;
      item_ptr->u16_56 = 0;
      item_ptr->u8_8c = 0;
    }
    while (owner_ptr != 0);
  }
  FUN_002e782c();
  if (value)
  {
    do
    {
      owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002da5a4_tmp4, target_ptr->ptr_0);
      data_word = (u32) owner_ptr->s8_8f;
      word = owner_ptr->u8_8e;
      if ((data_word & 1) != 0)
      {
        if (((word & 1) != 0) && (((GenCode ) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_00_002da5a4_tmp2, owner_ptr->ptr_90)->voidptr_0)) != 0))
        {
          GT_LOAD_FN(Vcall_002da5a4_1, GT_LOAD_P(Vtable_002da5a4_obj1, ((LocalView_p2r9g_b11_00_002da5a4_obj1 *) (((u8 *) owner_ptr) + 0x90))->ptr_0)->ptr_0)(owner_ptr);
        }
        if ((word & 2) == 0)
        {
          if (((word & 8) != 0) && ((status = (FnPtr_002da5a4_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_002da5a4_ptr, GT_LOAD_P(Vtable_002da5a4_obj1, ((LocalView_p2r9g_b11_00_002da5a4_obj1 *) (((u8 *) owner_ptr) + 0x90))->ptr_0)->ptr_18)), status != 0)))
          {
            (*status)(owner_ptr, 0);
          }
          if ((word & 4) == 0)
          {
            state = owner_ptr->s16_ea;
          }
          else
          {
            status = (FnPtr_002da5a4_ptr) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_002da5a4_ptr, GT_LOAD_P(Vtable_002da5a4_obj1, ((LocalView_p2r9g_b11_00_002da5a4_obj1 *) (((u8 *) owner_ptr) + 0x90))->ptr_0)->ptr_10));
            if (status == 0)
            {
              state = owner_ptr->s16_ea;
            }
            else
            {
              (*status)(owner_ptr, (data_word & 7) >> 2);
              state = owner_ptr->s16_ea;
            }
          }
          if (state < 0)
          {
            label_1:
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002da5a4_tmp2, owner_ptr->ptr_90);

          }
          else
          {
            item_ptr = (void *) FUN_002da52c(fvalue, owner_ptr, (data_word & 7) >> 2);
            object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002da5a4_tmp2, owner_ptr->ptr_90);
            if (item_ptr != 0)
            {
              if (GT_LOAD_FN(Vcall_002da5a4_2, object_ptr->ptr_14) != 0)
              {
                GT_LOAD_FN(Vcall_002da5a4_2, object_ptr->ptr_14)(owner_ptr, (s32) owner_ptr->s8_e8);
              }
              FUN_002e7808();
              if (owner_ptr->s8_e8 != '\0')
              {
                owner_ptr->u32_c = owner_ptr->u32_c & 0xffffffbd;
              }
              FUN_002e782c();
              goto label_1;
            }
          }
          if (GT_LOAD_FN(Vcall_002da5a4_3, object_ptr->ptr_8) != 0)
          {
            GT_LOAD_FN(Vcall_002da5a4_3, object_ptr->ptr_8)(fvalue, owner_ptr);
          }
        }
        else
        {
          FUN_002da0e4(owner_ptr, (data_word & 0x1f) >> 4);
        }
      }
      aux_ptr = ((u8 *) aux_ptr) + (-1);
      target_ptr = (LocalView_p2r9g_b11_00_002da5a4_ptr4 *) (((u8 *) target_ptr) + 4);
    }
    while (aux_ptr != 0);
  }
  return;
}
