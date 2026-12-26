/* GT PSP EBOOT 0x00111714 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_00111714(void)
{
  u8 *aux_ptr;
  u8 *temp_ptr;
  s32 offset;
  u8 *call_ptr;
  u8 *cursor;
  u8 *data_ptr;
  u8 *work_ptr;
  s32 delta;
  u8 *state_ptr;
  s32 distance;
  cursor = (void *) gen_arru8_004d9988;
  delta = 0;
  offset = 0;
  do
  {
    FUN_00136814(gen_arru8_004d9a08 + offset, 1);
    FUN_00136814(gen_arru8_004d9968 + offset, 0);
    if ((*cursor) < 0x32)
    {
      *cursor = 0x32;
    }
    else
      if (200 < (*cursor))
    {
      *cursor = 200;
    }
    delta = delta + 1;
    offset = offset + 0x28;
    cursor = (void *) (((u8 *) cursor) + 0x28);
  }
  while (delta != 4);
  state_ptr = (void *) gen_arru8_004d9a24;
  cursor = (void *) gen_arru8_004d9984;
  distance = 0;
  delta = 0;
  offset = 0;
  do
  {
    data_ptr = gen_arru8_004ede40 + offset;
    FUN_00332018(data_ptr, 0, 0x84);
    call_ptr = gen_arru8_004d9a08 + delta;
    distance = distance + 1;
    FUN_00136854(GenBitsF32((u32) 0x3cc6f2d5), GenDivF((float) (*state_ptr), 2550.0f), data_ptr, call_ptr, 0);
    aux_ptr = (void *) (((u8 *) state_ptr) + 1);
    temp_ptr = (void *) (((u8 *) state_ptr) + 2);
    state_ptr = (void *) (((u8 *) state_ptr) + 0x28);
    FUN_001368d8(GenBitsF32((u32) 0x3c5be3f9), GenDivF((float) (*aux_ptr), 2550.0f), GenDivF((float) (*temp_ptr), 2550.0f), data_ptr, call_ptr, 0);
    work_ptr = gen_arru8_004edc30 + offset;
    FUN_001369cc(data_ptr, call_ptr);
    FUN_00332018(work_ptr, 0, 0x84);
    call_ptr = gen_arru8_004d9968 + delta;
    offset = offset + 0x84;
    delta = delta + 0x28;
    FUN_00136854(GenBitsF32((u32) 0x3cc6f2d5), GenDivF((float) (*cursor), 2550.0f), work_ptr, call_ptr, 0);
    aux_ptr = (void *) (((u8 *) cursor) + 1);
    temp_ptr = (void *) (((u8 *) cursor) + 2);
    cursor = cursor + 0x28;
    FUN_001368d8(GenBitsF32((u32) 0x3c5be3f9), GenDivF((float) (*aux_ptr), 2550.0f), GenDivF((float) (*temp_ptr), 2550.0f), work_ptr, call_ptr, 0);
    FUN_001369cc(work_ptr, call_ptr);
  }
  while (distance != 4);
  return;
}
