/* GT PSP EBOOT 0x00323780 - choose clamped table sizes and count valid slots for three buffers */
#include "gen_bulk2_2c_p.h"

void gen_2c_p_00323780(GenObj_2c_p_arg0_e9ced3 *object)
{
  u8 mapping_byte;
  u8 *cursor_byte;
  s32 count;
  u16 stored_count;
  s32 candidate_index;
  const u32 *sample_table;

  count = gen_callee_00322eb8((s32)object->f_40, 0x11e, 0xf) + 1;
  stored_count = (u16)count;
  if (count < 0x101)
  {
    count = 0x101;
    stored_count = 0x101;
  }
  object->f_44 = stored_count;
  gen_callee_003236bc(object, (s32)object->f_40, count);
  count = gen_callee_00322eb8((s32)object->f_48, 0x1e, 0xf) + 1;
  stored_count = (u16)count;
  if (count < 1)
  {
    count = 1;
    stored_count = 1;
  }
  object->f_4c = stored_count;
  gen_callee_003236bc(object, (s32)object->f_48, count);
  gen_callee_003236b4(object);
  gen_callee_00322eb8((s32)object->f_50, 0x13, 7);
  cursor_byte = gen_arru8_004dcc76;
  candidate_index = 0x12;
  mapping_byte = gen_u8_004dcc76;
  sample_table = GT_LOAD_P(void, object->f_50_ptr);
  while (1)
  {
    cursor_byte = cursor_byte - 1;
    if (sample_table[(u32)mapping_byte * 4] != 0)
    {
      break;
    }
    candidate_index = candidate_index - 1;
    if (candidate_index == -1)
    {
      break;
    }
    mapping_byte = *cursor_byte;
  }
  stored_count = 4;
  if (3 < (candidate_index + 1))
  {
    stored_count = (u16)(candidate_index + 1);
  }
  object->f_54 = stored_count;
  return;
}
