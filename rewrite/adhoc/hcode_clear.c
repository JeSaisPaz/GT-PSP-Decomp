/* GT PSP EBOOT 0x0028c888 - clear HCode instructions and scope link. */
#include "adhoc.h"

void adhoc_hcode_clear(GtAdhocCode *self)
{
    GtAdhocInst *inst;
    GtAdhocInst *new_inst;
    GtAdhocInst *slot GT_SLOT_INIT;
    GtAdhocInst *tmp GT_SLOT_INIT;

    inst = GT_LOAD_P(GtAdhocInst, self->inst);
    if (inst == 0)
        gt_assert_fail("HInst");
    if ((s32)(gt_u32_from_ptr(GT_LOAD_P(GT_PTR32(GtAdhocInstr), inst->instr_end)) -
              gt_u32_from_ptr(GT_LOAD_P(GT_PTR32(GtAdhocInstr), inst->instr_begin))) >> 2 != 0) {
        new_inst = (GtAdhocInst *)gt_alloc(0x3C, 4);
        adhoc_hinst_init(new_inst);
        slot = new_inst;
        gt_holder_copy_257ab8(&tmp, &slot);
        gt_holder_assign(&self->inst, tmp);
        gt_holder_release(&tmp);
    }
    if (GT_LOAD_P(GtAdhocObject, self->scope) != 0)
        gt_obj_release_weak(GT_LOAD_P(GtAdhocObject, self->scope));
    GT_STORE_P(self->scope , 0);
}
