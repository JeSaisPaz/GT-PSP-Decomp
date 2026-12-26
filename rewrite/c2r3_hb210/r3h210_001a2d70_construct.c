/* GT PSP EBOOT 0x001a2d70 - construct. */
#include "c2r3_hb210.h"
void r3h210_001a2d70_construct(R3Hb210CtorObject *self, R3Hb210Ref *argument)
{
    GT_PTR32(R3Hb210Ref) arg_value;
    GT_STORE_P(arg_value, argument);
    r3_hb210_base_ctor_00272acc(self);
    GT_STORE_P(self->vtable_000 , &r3_hb210_vtable_004b6f98);
    r3_hb210_assign_0019f2b4(&self->slot_014, &arg_value);
    self->word_018 = 3;
    self->word_01c = 2;
    r3_hb210_assign_0020bd28(&self->slot_020, &r3_hb210_empty_tag_004f2ed8);
    r3_hb210_assign_0020bd28(&self->slot_024, &r3_hb210_empty_tag_004f2ed8);
    r3_hb210_assign_00272aac(&self->slot_028, &r3_hb210_empty_tag_004f2ed8);
    r3_hb210_assign_00272aac(&self->slot_02c, &r3_hb210_empty_tag_004f2ed8);
    r3_hb210_assign_00272aac(&self->slot_030, &r3_hb210_empty_tag_004f2ed8);
    r3_hb210_assign_00272aac(&self->slot_034, &r3_hb210_empty_tag_004f2ed8);
    self->word_038 = 3;
}
