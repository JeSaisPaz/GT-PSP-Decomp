/* GT PSP EBOOT 0x004731d4 - leaf helper */
#include "r8u_t29.h"

void r8u_t29_004731d4(GenObj_t29_arg0_4c9e50 *object)
{
  u32 state;
  s32 raw;
  GenObj_t29_004731d4_tmp2 *entry;
  GT_STORE_P(object->f_0 , gen_tbl_004d7df0);
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_14 = 0;
  object->f_18 = 0;
  gen_callee_0035a0ec(&object->f_1c);
  GT_STORE_P(object->f_0 , gen_tbl_004d8298);
  object->f_20 = 0;
  gen_callee_0035d528(((void *) object) + 0x24, &object->f_20);
  object->f_7c = 0x400;
  object->f_2c = 0;
  object->f_30 = 0;
  object->f_34 = 0;
  object->f_38 = 0;
  object->f_3c = 0;
  object->f_40 = 0;
  object->f_44 = 0;
  object->f_48 = 0;
  object->f_4c = 0;
  object->f_50 = 0;
  object->f_54 = 0;
  object->f_58 = 0;
  object->f_5c = 0;
  object->f_60 = 0;
  object->f_64 = 0;
  object->f_68 = 0;
  object->f_6c = 0;
  object->f_70 = 0;
  object->f_74 = 0;
  object->f_78 = 0;
  object->f_80 = 0;
  object->f_81 = 0;
  object->f_82 = 0;
  object->f_83 = 0;
  object->f_84 = 0;
  object->f_88 = 0;
  object->f_8c = 0;
  GT_STORE_P(object->f_90 , 0);
  object->f_94 = 0;
  object->f_98 = 0;
  object->f_9c = 0;
  object->f_a0 = 0;
  state = gen_callee_003582b0(gen_arrs32_0056e1c8);
  if ((state < GT_LOAD_P(GenObj_t29_004731d4_tmp2, object->f_1c)->f_8) && ((*((s32 *) (void *) ((u8 *) GT_LOAD_P(GenObj_t29_004731d4_tmp2, GT_LOAD_P(GenObj_t29_004731d4_tmp2, object->f_1c)->f_4) + state * 4))) != 0))
  {
    state = gen_callee_003582b0(gen_arrs32_0056e1c8);
    entry = GT_LOAD_P(GenObj_t29_004731d4_tmp2, object->f_1c);
    if (entry->f_8 <= state)
    {
      gen_callee_003569fc();
    }
    raw = *((s32 *) (void *) ((u8 *) GT_LOAD_P(GenObj_t29_004731d4_tmp2, entry->f_4) + state * 4));
    if (raw == 0)
    {
      gen_callee_003569fc();
    }
    entry = (GenObj_t29_004731d4_tmp2 *) r8u_word_ptr((u32) raw);
    GT_STORE_P(object->f_90 , entry);
  }
  return;
}
