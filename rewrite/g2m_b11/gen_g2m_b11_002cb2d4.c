/* GT PSP EBOOT 0x002cb2d4 - leaf helper */
#include "g2m_b11.h"
s32 gen_g2m_b11_002cb2d4(Arg0Object_24546d *value)
{
  float value_f;
  value_f = GenMulF((float) value->s32_f0, 1e-06f);
  FUN_002bb990(gen_arru8_00573204);
  FUN_002bb9b4(gen_arru8_00573204);
  FUN_002bb924(value_f, gen_arru8_00573204);
  FUN_002bb948(value_f, gen_arru8_00573204);
  FUN_002bb96c(value_f, gen_arru8_00573204);
  FUN_003562d4();
  FUN_002cb010(value);
  FUN_002bbf20(gen_arru8_005731d0, gen_code_002bbc28);
  thunk_FUN_00354ee4(value);
  sceKernelDelayThread_0032a2b8(800);
  FUN_003550d0();
  return FUN_003562e8();
}
