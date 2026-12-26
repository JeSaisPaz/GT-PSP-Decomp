/* GT PSP EBOOT 0x0006b51c - leaf helper */
#include "p2r9s_b01_00.h"
void p2r9s_p2r9s_b01_00_0006b51c(Arg0Object_81b5e4 *value, u32 value2_word, s8 *object3, u8 *object4, float fvalue5, float fvalue6, float fvalue7, float fvalue8, float fvalue9)
{
  u8 value2 = (u8) value2_word;
  u32 result;
  void *cursor;
  u32 call_result;
  if ((object3 == 0) || ((*object3) == '\0'))
  {
    FUN_0006b450(value);
    return;
  }
  FUN_002ef22c((LocalView_p2r9s_b01_00_NestedView_0006b51c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_0006b51c_1, value->ptr_70)) + 0x90), fvalue5, fvalue6, fvalue7, fvalue8);
  GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_0006b51c_1, value->ptr_70)->u8_138 = value2;
  GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_0006b51c_1, value->ptr_70)->u32_13c = gt_fpu_bits(fvalue9);
  result = FUN_00331f60(object3);
  fn_str_basic_string_assign_003905c4((LocalView_p2r9s_b01_00_NestedView_0006b51c_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_0006b51c_1, value->ptr_70)) + 0x130), object3, result);
  cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_0006b51c_1, value->ptr_70);
  if (object4 == 0)
  {
    object4 = (void *) gen_arru8_00485158;
  }
  call_result = FUN_00331f60(object4);
  fn_str_basic_string_assign_8369_003905c4(cursor + 0x134, object4, call_result);
  return;
}
