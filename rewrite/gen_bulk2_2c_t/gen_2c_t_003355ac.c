/* GT PSP EBOOT 0x003355ac - leaf helper */
#include "gen_bulk2_2c_t.h"

GenObj_2c_t_arg0_4bd420 *gen_2c_t_003355ac(GenObj_2c_t_arg0_4bd420 *object, u32 value2, GenObj_2c_t_arg2_8b80d1 *value3, GenObj_2c_t_arg2_8b80d1 *value4)
{
  GenFrame_003355ac frame;
  GenObj_2c_t_003355ac_tmp *entry;
  GenObj_2c_t_003355ac_ptr *entry2;
  (void) value2;
  entry = GT_LOAD_P(GenObj_2c_t_003355ac_tmp, value3->f_4);
  GT_STORE_P(object->f_0 , gen_tbl_004d68f8);
  GT_STORE_P(object->f_4 , entry);
  if (entry != 0)
  {
    entry->f_4 = entry->f_4 + 1;
  }
  entry = GT_LOAD_P(GenObj_2c_t_003355ac_tmp, value4->f_4);
  GT_STORE_P(object->f_0 , gen_tbl_004d6908);
  if ((entry != 0) && (((u16) entry->f_8) != 5))
  {
    entry = gen_callee_0035e344(0x24);
    gen_callee_00334c78(entry, 1, value3, value4);
    if (entry != 0)
    {
      entry->f_4 = entry->f_4 + 1;
    }
    GT_STORE_P(frame.f_30 , gen_tbl_004d6908);
    GT_STORE_P(frame.f_2c , entry);
    if (((void *) ((void *) object)) != (&frame.f_30))
    {
      entry2 = (void *) GT_LOAD_P(GenObj_2c_t_003355ac_tmp, object->f_4);
      if ((entry2 != 0) && ((entry = GT_LOAD_P(GenObj_2c_t_003355ac_tmp, entry2->f_4), GT_STORE_P(entry2->f_4 , ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) ((void *) entry))))))))))))) + (-1)), (((void *) entry) + (-1)) == 0)))
      {
        GT_LOAD_FN(GenVfn_003355ac_1, GT_LOAD_P(GenVt_003355ac_ptr, entry2->f_0)->f_4)(entry2);
      }
      GT_STORE_P(object->f_4 , GT_LOAD_P(GenObj_2c_t_003355ac_tmp, frame.f_2c));
      if (GT_LOAD_P(GenObj_2c_t_003355ac_tmp, frame.f_2c) != 0)
      {
        GT_LOAD_P(GenObj_2c_t_003355ac_tmp, frame.f_2c)->f_4 = GT_LOAD_P(GenObj_2c_t_003355ac_tmp, frame.f_2c)->f_4 + 1;
      }
    }
    gen_callee2_0044cccc(&frame.f_30);
  }
  return object;
}
