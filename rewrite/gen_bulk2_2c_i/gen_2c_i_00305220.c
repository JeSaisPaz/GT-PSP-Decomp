/* GT PSP EBOOT 0x00305220 - leaf helper */
#include "gen_bulk2_2c_i.h"

void gen_2c_i_00305220(s32 *object)
{
  s32 offset;
  offset = gen_callee_0035e344(0x1ac);
  gen_callee_00305f98(offset + 0x10);
  *object = offset;
  gen_callee_00304ae0(object);
  return;
}
