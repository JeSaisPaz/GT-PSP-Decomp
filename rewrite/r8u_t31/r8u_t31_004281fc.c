/* GT PSP EBOOT 0x004281fc - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *r8u_t31_004281fc(GenObj_t31_arg0_e295ef *value, void *value2, void *value3)
{
  GenFrame_004281fc frame;
  void *handle;
  void *handle2;
  GenObj_t31_004281fc_tmp3 *entry;
  GenObj_t31_004281fc_tmp4 *entry2;
  s32 offset;
  handle = R8U_P(((s32) ((u32) ((R8U_A((void *) value3) + value->f_4) >> 2) * 0xaaaaaaabu)));
  entry = value2;
  if (0 < R8U_A(handle))
  {
    offset = 0;
    entry2 = value3;
    do
    {
      gen_callee_0026623c(entry, entry2);
      handle2 = R8U_P(R8U_A((void *) entry) + 8);
      entry->f_4 = entry2->f_4;
      offset = offset + 1;
      entry = R8U_P(R8U_A((void *) entry) + 0xc);
      if (R8U_A(handle2) != R8U_A(&entry2->f_8))
      {
        gen_callee3_00257ad8(handle2, entry2->f_8);
      }
      entry2 = R8U_P(R8U_A((void *) entry2) + 0xc);
    }
    while (R8U_A(handle) != offset);
  }
  gen_callee2_00427500(entry, value->f_4_u32, frame.f_40);
  value->f_4_u32 = value->f_4 - (((s32) (((void *) value3) - ((void *) value2))) & 0xfffffffcU);
  return value2;
}
