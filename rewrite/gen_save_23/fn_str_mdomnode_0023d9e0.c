/* GT PSP EBOOT 0x0023d9e0 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_save_23_arg0_c7791b *fn_str_mdomnode_0023d9e0(GenObj_save_23_arg0_c7791b *object, GenObj_save_23_arg1_d0c0d1 *value2)
{
  GenFrame_0023d9e0 frame;
  s32 offset;
  u32 *handle;
  GenObj_save_23_0023d9e0_ptr2 *entry;
  GenObj_save_23_0023d9e0_tmp2 *entry2;
  GenFp_0023d9e0_ptr3 word;
  gen_callee_9faff8_0027d3f4(object);
  entry2 = GT_LOAD_P(GenObj_save_23_0023d9e0_tmp2, value2->f_38);
  if (entry2 != (((void *) value2) + 0x30))
  {
    do
    {
      entry = GT_LOAD_P(GenObj_save_23_0023d9e0_ptr2, object->f_0);
      if (entry == 0)
      {
        gen_callee_c7890d_00257b7c(gen_arru8_004a9c6c);
      }
      word = GT_LOAD_FN(GenFp_0023d9e0_ptr3, GT_LOAD_P(GenVt_0023d9e0_ptr2, entry->f_0)->f_a0);
      gen_callee_90caa8_002692d4(frame.f_34, ((void *) entry2) + 0x10);
      offset = entry2->f_14;
      if (offset == 0)
      {
        gen_callee_c7890d_00257b7c(gen_str_004a9bfc);
      }
      gen_callee_5dc774_00384f44(&frame.f_3c, offset + 0x44);
      gen_callee_90caa8_002692d4(frame.f_38, &frame.f_3c);
      (*word)(entry, frame.f_34, frame.f_38);
      gen_callee_3403e7_002579ec(frame.f_38);
      handle = (void *) (GT_LOAD_P(u8, frame.f_3c) + (-0xc));
      if ((handle != gen_arru32_00570fd0) && ((offset = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_3c) + (-4), 0xffffffff), offset < 1)))
      {
        gen_callee_dfb6e0_0038142c(handle, frame.f_40);
      }
      gen_callee_3403e7_002579ec(frame.f_34);
      entry2 = gen_callee_72adbf_0035b100(entry2);
    }
    while ((((void *) value2) + 0x30) != entry2);
  }
  return object;
}
