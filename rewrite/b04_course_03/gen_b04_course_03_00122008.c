/* GT PSP EBOOT 0x00122008 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_00122008(Arg0Object_9da4d1 *value)
{
  void *aux_ptr;
  s32 offset;
  offset = 0;
  aux_ptr = ((void *) value) + 0xc0;
  value->u8_b0 = 0;
  value->u8_b1 = 0;
  value->u32_b4 = 0;
  value->u32_b8 = 0;
  do
  {
    offset = offset + 1;
    FUN_3070_0034a648(aux_ptr);
    aux_ptr = ((u8 *) aux_ptr) + 0x40;
  }
  while (offset != 4);
  value->u8_bc = 1;
  value->u32_1c0 = 0;
  return;
}
