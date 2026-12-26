/* GT PSP EBOOT 0x0031868c - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_0031868c(GenObj_2c_m_arg0_3bbd2b *value, u32 value2, u32 value3, s32 value4)
{
  GenObj_2c_m_0031868c_tmp *entry;
  GenObj_2c_m_0031868c_tmp2 *entry2;
  void *handle;
  GenObj_2c_m_0031868c_tmp4 *entry3;
  (void) value2;
  gen_callee_00330d40(((void *) value) + 4);
  entry = 0;
  handle = GT_LOAD_P(void, value->f_18);
  entry3 = 0;
  while (entry2 = (void *) entry3, entry3 = handle, entry3 != 0)
  {
    handle = GT_LOAD_P(GenObj_2c_m_0031868c_tmp, entry3->f_2c);
    if ((entry3->f_34 <= value4) && ((entry3->f_34 != value4) || (entry3->f_30 <= value3)))
    {
      if (entry2 == 0)
      {
        GT_STORE_P(value->f_18 , handle);
      }
      else
      {
        GT_STORE_P(entry2->f_2c , handle);
      }
      GT_STORE_P(entry3->f_2c , entry);
      entry = (void *) entry3;
      entry3 = (void *) entry2;
    }
  }

  gen_callee_00330d80(((void *) value) + 4);
  while (entry != 0)
  {
    entry3 = GT_LOAD_P(GenObj_2c_m_0031868c_tmp4, entry->f_2c);
    gen_callee_00324d04(entry);
    entry = (void *) entry3;
  }

  return;
}
