/* GT PSP EBOOT 0x002b10fc - initialise an HInst frame metadata object. */
#include "adhoc.h"

void adhoc_hinst_init(GtAdhocInst *self)
{
    gt_hany_ctor(self);
    GT_STORE_P(self->vtbl , &gt_hinst_vtable_004d1798);
    self->field_0c = 0;
    self->stack_size = 0;
    self->local_count = 0;
    self->static_count = 0;
    GT_STORE_P(self->instr_begin , 0);
    GT_STORE_P(self->instr_end , 0);
    GT_STORE_P(self->instr_cap , 0);
    GT_STORE_P(self->source , gt_adhoc_empty_string);
    GT_STORE_P(self->name , gt_adhoc_empty_string);
    self->line = 0;
    self->version = 0;
    self->has_debug = 1;
    self->has_rest = 0;
}
