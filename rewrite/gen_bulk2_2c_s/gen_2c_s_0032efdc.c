/* GT PSP EBOOT 0x0032efdc - leaf helper */
#include "gen_bulk2_2c_s.h"

void *gen_2c_s_0032efdc(void *value, GenObj_2c_s_arg1_a7faff *value2)
{
  GenFrame_0032efdc frame;
  u32 word;
  gen_callee_00330d40(((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) value2))))))))))))) + 4);
  word = value2->f_c;
  frame.f_9a = 2;
  frame.f_98 = (u16) value2->f_10;
  frame.f_be = 3;
  frame.f_96 = (u16) value2->f_11;
  frame.f_bc = 0x12;
  frame.f_ba = (u8) (((u32) word) >> 8);
  frame.f_b9 = (u8) (((u32) word) >> 0x10);
  frame.f_bb = (u8) word;
  gen_callee_00330d80(((void *) value2) + 4);
  gen_callee_0031d5b8(value, 0, frame.f_9c, frame.f_c0, 0);
  return value;
}
