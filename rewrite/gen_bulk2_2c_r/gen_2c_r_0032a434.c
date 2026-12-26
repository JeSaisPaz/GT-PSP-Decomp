/* GT PSP EBOOT 0x0032a434 - leaf helper */
#include "gen_bulk2_2c_r.h"

void gen_2c_r_0032a434(void)
{
  GenFrame_0032a434 frame;
  u32 result;
  u32 result2;
  u32 result3;
  GenObj_2c_r_0032a434_ptr2 *entry;
  u32 word;
  u32 word2;
  GenObj_2c_r_0032a434_ptr2 *entry2;
  s32 offset;
  u32 word3;
  gen_callee_00332018(frame.f_80, 0, 0x6c);
  frame.f_80[0] = 0x6c;
  result = gen_callee_004769e8();
  gen_callee_00476a80(result, frame.f_80);
  result2 = gen_callee_00476888();
  result3 = gen_callee_0032a13c(frame.f_50);
  word3 = ~result3;
  if (((s32) (__INTPTR_TYPE__) ((u32) ((s32) word3))) < ((s32) (__INTPTR_TYPE__) gen_data_00564d88))
  {
    entry2 = ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) gen_arru32_00564dc0)))))))))))) + ((s32) ((gen_data_00564d88 + (-1)) * 0xc));
    offset = gen_data_00564d88;
    do
    {
      word = entry2->f_4;
      entry = ((void *) entry2) + 12;
      word2 = entry2->f_8;
      offset = offset + (-1);
      entry->f_0 = entry2->f_0;
      entry2 = ((void *) entry2) + (-12);
      entry->f_4 = word;
      entry->f_8 = word2;
    }
    while (((s32) word3) < offset);
  }
  offset = word3 * 0xc;
  gen_data_00564d88 = gen_data_00564d88 + 1;
  *((s32 *) (((void *) gen_arrs32_00564dc8) + offset)) = frame.f_4c + frame.f_50;
  *((u32 *) (((void *) gen_arru32_00564dc0) + offset)) = result;
  *((s32 *) (((void *) gen_arrs32_00564dc4) + offset)) = frame.f_50;
  gen_callee_004768a8(result2);
  return;
}
