/* GT PSP EBOOT 0x000f174c - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f174c(void)
{
  u8 *aux_ptr;
  u8 *temp_ptr;
  s32 offset;
  u8 *call_ptr;
  u8 *data_ptr;
  u8 *work_ptr;
  call_ptr = gen_arru8_004d96e4;
  offset = 0;
  do
  {
    offset = offset + 1;
    FUN_00136814(call_ptr, 0);
    call_ptr = call_ptr + 0x28;
  }
  while (offset != 4);
  work_ptr = (void *) gen_arru8_004d9700;
  data_ptr = gen_arru8_004d96e4;
  call_ptr = gen_arru8_004e5c88;
  offset = 0;
  do
  {
    FUN_00332018(call_ptr, 0, 0x84);
    offset = offset + 1;
    FUN_00136854(GenBitsF32((u32) 0x3cc6f2d5), GenDivF((float) (*work_ptr), 2550.0f), call_ptr, data_ptr, 0);
    aux_ptr = (void *) (((u8 *) work_ptr) + 1);
    temp_ptr = (void *) (((u8 *) work_ptr) + 2);
    work_ptr = (void *) (((u8 *) work_ptr) + 0x28);
    FUN_001368d8(GenBitsF32((u32) 0x3c5be3f9), GenDivF((float) (*aux_ptr), 2550.0f), GenDivF((float) (*temp_ptr), 2550.0f), call_ptr, data_ptr, 0);
    FUN_001369cc(call_ptr, data_ptr);
    call_ptr = call_ptr + 0x84;
    data_ptr = data_ptr + 0x28;
  }
  while (offset != 4);
  return;
}
