/* GT PSP EBOOT 0x002ffce4 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#include "../include/gt_fpu.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002ffce4(GenObj_2c_retry_arg0_679264 *object, s32 value2, u32 value3, GenObj_2c_retry_arg3_eaf14e *value4, GenObj_2c_retry_arg4_155f2f *object5)
{
  s16 state;
  GenObj_2c_retry_002ffce4_tmp *entry;
  s32 offset;
  if ((-1) < value4->f_4)
  {
    offset = object->f_0;
    entry = ((void *) GT_LOAD_P(GenObj_2c_retry_002ffce4_tmp, object->f_60)) + (value4->f_4 * 0x54);
    while (1)
    {
      if (entry == 0)
        break;
      if (entry->f_50 < 3)
      {
        GT_LOAD_FN(GenVfn_002ffce4_1, GT_LOAD_P(GenVt_002ffce4_object5, object5->f_0)->f_8)(gt_fpu_from_bits(entry->f_34), gt_fpu_from_bits(entry->f_24), gt_fpu_from_bits(entry->f_2c), object5, offset + (value2 * 0xf0), value3, ((void *) entry) + 0x18, ((void *) entry) + 0xc, entry);
        state = entry->f_52;
      }
      else
      {
        state = entry->f_52;
      }
      if (state < 0)
      {
        return;
      }
      entry = ((void *) GT_LOAD_P(GenObj_2c_retry_002ffce4_tmp, object->f_60)) + (state * 0x54);
    }

  }
  return;
}
