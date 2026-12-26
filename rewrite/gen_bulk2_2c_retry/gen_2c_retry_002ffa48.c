/* GT PSP EBOOT 0x002ffa48 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002ffa48(GenObj_2c_retry_arg0_74912f *object)
{
  GenObj_2c_retry_002ffa48_ptr *entry;
  entry = GT_LOAD_P(GenObj_2c_retry_002ffa48_ptr, object->f_0);
  if (entry->f_10 == (((s32) ((u32) (((s32) (((void *) GT_LOAD_P(u32, entry->f_4)) - ((void *) GT_LOAD_P(u32, entry->f_0)))) >> 4) * 0xeeeeeeefu))))
  {
    entry->f_e = 0xffff;
    entry->f_10 = 0;
    entry->f_c = 0xffff;
    gen_callee_2732d4_00445a28(entry, GT_LOAD_P(u32, entry->f_0), GT_LOAD_P(u32, entry->f_4));
  }
  if (entry->f_54 == (((s32) (((void *) GT_LOAD_P(u16, entry->f_48)) - ((void *) GT_LOAD_P(u16, entry->f_44)))) >> 3))
  {
    entry->f_52 = 0xffff;
    entry->f_54 = 0;
    entry->f_50 = 0xffff;
    gen_callee_8a9c36_00445b00(&entry->f_44, GT_LOAD_P(u16, entry->f_44), GT_LOAD_P(u16, entry->f_48));
  }
  if (entry->f_70 == (((s32) ((u32) (((s32) (((void *) GT_LOAD_P(u32, entry->f_64)) - ((void *) GT_LOAD_P(u32, entry->f_60)))) >> 2) * 0x3cf3cf3du))))
  {
    entry->f_6e = 0xffff;
    entry->f_70 = 0;
    entry->f_6c = 0xffff;
    gen_callee_8c040e_00445c28(&entry->f_60, GT_LOAD_P(u32, entry->f_60), GT_LOAD_P(u32, entry->f_64));
  }
  if (entry->f_8c == (((s32) ((u32) (((s32) (((void *) GT_LOAD_P(u16, entry->f_80)) - ((void *) GT_LOAD_P(u16, entry->f_7c)))) >> 1) * 0xaaaaaaabu))))
  {
    entry->f_8a = 0xffff;
    entry->f_8c = 0;
    entry->f_88 = 0xffff;
    gen_callee_6330d1_00445d08(&entry->f_7c, GT_LOAD_P(u16, entry->f_7c), GT_LOAD_P(u16, entry->f_80));
    return;
  }
  return;
}
