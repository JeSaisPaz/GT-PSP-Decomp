/* GT PSP EBOOT 0x0012c6dc - leaf helper */
#include "p2r9g_b04_00.h"
u32 fn_str_s_s_dbt_0012c6dc(s32 value, u32 value2_word)
{
  u8 value2 = (u8) value2_word;
  Frame_0012c6dc frame;
  void *aux_ptr;
  void *temp_ptr;
  void *cursor;
  void *call_ptr;
  LocalView_p2r9g_b04_00_0012c6dc_ptr *object_ptr;
  u8 *data_ptr;
  object_ptr = (LocalView_p2r9g_b04_00_0012c6dc_ptr *) (((u8 *) gen_arrs32_004ee97c) + value);
  if (object_ptr->s32_0 == 0)
  {
    aux_ptr = (void *) FUN_0035e344(100);
    FUN_00134554(aux_ptr);
    GT_STORE_P(object_ptr->ptr_0 , (void *) aux_ptr);
    temp_ptr = (void *) FUN_001323fc();
    data_ptr = (void *) GT_LOAD_P(u8, gen_tbl_004d9e38[value]);
    temp_ptr = ((u8 *) temp_ptr) + 0xc;
    cursor = (void *) FUN_00331f60(temp_ptr);
    call_ptr = (void *) FUN_91c7_00331f60(data_ptr);
    aux_ptr = (void *) ((__INTPTR_TYPE__) (((u8 *) __builtin_alloca(((u32) ((__UINTPTR_TYPE__) ((void *) (((u8 *) (((u32) ((__UINTPTR_TYPE__) call_ptr)) + cursor)) + 0x23U)))) & 0xfffffff0) - (u8 *) frame.slot_40)));
    cursor = ((u8 *) (((u32) ((__UINTPTR_TYPE__) call_ptr)) + cursor)) + 5;
    FUN_fixe41c99_0033367c(gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) frame.slot_40 + (u32) (__UINTPTR_TYPE__) aux_ptr), cursor, gen_str_0049df20, temp_ptr, data_ptr);
    FUN_fix938d81_00134bec(object_ptr->s32_0, gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) frame.slot_40 + (u32) (__UINTPTR_TYPE__) aux_ptr));
    object_ptr = (LocalView_p2r9g_b04_00_0012c6dc_ptr *) (((u8 *) gen_arrs32_004ee96c) + value);
    if ((value2 == '\x01') && (object_ptr->s32_0 == 0))
    {
      call_ptr = (void *) FUN_0035e344(0xc);
      FUN_00133e04(call_ptr);
      GT_STORE_P(object_ptr->ptr_0 , (void *) call_ptr);
      FUN_fixe41c99_0033367c(gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) frame.slot_40 + (u32) (__UINTPTR_TYPE__) aux_ptr), cursor, gen_str_0049df2c, temp_ptr, data_ptr);
      FUN_fix938d81_00133ebc(object_ptr->s32_0, gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) frame.slot_40 + (u32) (__UINTPTR_TYPE__) aux_ptr));
    }
  }
  return 1;
}
