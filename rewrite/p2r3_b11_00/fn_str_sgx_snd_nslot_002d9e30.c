/* GT PSP EBOOT 0x002d9e30 - leaf helper */
#include "p2r3_b11_00.h"
u32 fn_str_sgx_snd_nslot_002d9e30(u32 value)
{
  Frame_002d9e30 frame;
  u8 word;
  LocalView_p2r3_b11_00_002d9e30_ptr *object_ptr;
  s32 offset;
  FUN_00332018(gen_arru32_0053c674, 0, 700);
  FUN_02ec_002d4960(value, gen_str_0048d00c, frame.slot_20, 0x20);
  gen_data_0053c6a4 = 0x1000;
  gen_data_0053c6a0 = 0x1000;
  object_ptr = (void *) gen_arru32_0053c674;
  offset = 0x1f;
  do
  {
    offset = offset + (-1);
    object_ptr->u32_34 = 0x1000;
    object_ptr->u32_38 = 0x1000;
    object_ptr->u32_134 = 0;
    object_ptr->u32_138 = frame.slot_20[0] + (-1);
    object_ptr = ((void *) object_ptr) + 8;
  }
  while ((-1) < offset);
  gen_data_0053c69c = frame.slot_20[0];
  GT_STORE_P(gen_ptr_0053c698 , (GT_PTR32(void) *) fn_sgxsys_35d9_002d44b4(frame.slot_20[0] << 8, 1));
  word = GT_LOAD_P(void, gen_ptr_0053c698) != 0;
  if (word)
  {
    GT_STORE_P(gen_ptr_0053c678 , (GT_PTR32(void) *) gen_arru8_0053c678);
    gen_data_0053c684 = 0;
    gen_data_0053c690 = 0xffffffff;
    GT_STORE_P(gen_ptr_0053c67c , (GT_PTR32(void) *) gen_arru8_0053c678);
    gen_data_0053c680 = 0xffffffff;
    GT_STORE_P(gen_ptr_0053c688 , (GT_PTR32(void) *) gen_arru8_0053c688);
    GT_STORE_P(gen_ptr_0053c68c , (GT_PTR32(void) *) gen_arru8_0053c688);
    gen_data_0053c694 = 0;
    FUN_002d4c18(gen_arru8_0053c688, GT_LOAD_P(void, gen_ptr_0053c698), gen_data_0053c69c, 0x100);
    gen_data_0053c674 = 1;
  }
  return (u8) (word);
}
