/* GT PSP EBOOT 0x0028cfe4 - construct an HCode at a given frame version. */
#include "adhoc.h"

void adhoc_hcode_ctor(GtAdhocCode *self, u32 version)
{
    GtAdhocInst *inst;
    GtAdhocInst *slot GT_SLOT_INIT;

    gt_hvalue_base_ctor(self);
    GT_STORE_P(self->vtbl , &gt_hcode_vtable_004b2c98);
    GT_STORE_P(self->scope , 0);
    GT_STORE_P(self->params_begin , 0);
    GT_STORE_P(self->params_end , 0);
    GT_STORE_P(self->params_cap , 0);
    GT_STORE_P(self->captured_begin , 0);
    GT_STORE_P(self->captured_end , 0);
    GT_STORE_P(self->captured_cap , 0);
    inst = (GtAdhocInst *)gt_alloc(0x3C, 4);
    adhoc_hinst_init(inst);
    slot = inst;
    gt_holder_copy_257ab8(&self->inst, &slot);
    inst = GT_LOAD_P(GtAdhocInst, self->inst);
    if (inst == 0)
        gt_assert_fail("HInst");
    inst->version = version;
}
