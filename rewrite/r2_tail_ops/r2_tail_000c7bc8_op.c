/* GT PSP EBOOT 0x000c7bc8 - clear track/race record tables */
#include "r2_tail_ops.h"

void r2_tail_000c7bc8_op(R2TailObj_000c7bc8 *self)
{
  u32 i;

  self->f_2c = 0xffffffffu;
  for (i = 0; i < 36; i++)
  {
    R2TailSlotA_000c7bc8 *slot = &self->views.view_a.slots[i];
    slot->f_8 = 0;
    slot->f_c = 0;
    slot->f_10 = 0;
    slot->f_14 = 0;
    slot->f_18 = 0;
    slot->f_1c = 0;
  }
  for (i = 0; i < 36; i++)
  {
    R2TailSlotB_000c7bc8 *slot = &self->views.view_b.slots[i];
    slot->f_0 = 0;
    slot->f_4 = 0;
    slot->f_8 = 0;
  }
  for (i = 0; i < 36; i++)
  {
    R2TailRecC_000c7bc8 *rec = &self->rec_c[i];
    rec->f_0 = 0;
    rec->f_4 = 0;
    rec->f_8 = 0;
    rec->f_c = 0;
    rec->f_10 = 0;
    rec->f_14 = 0;
    rec->f_18 = 0;
    rec->f_1c = 1.0f;
    rec->f_20 = 0;
  }
  self->f_63c = 0;
}
