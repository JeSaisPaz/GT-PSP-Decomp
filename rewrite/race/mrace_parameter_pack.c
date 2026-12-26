/* GT PSP EBOOT 0x000479D0 - mrace_parameter_pack. */
#include "race.h"

u32 mrace_parameter_pack(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    RaceParameterHandle *h;
    u8 *buffer;
    u32 size;

    (void)argc;
    (void)argv;
    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    size = race_parameter_pack_size();
    buffer = gt_mem_alloc(0x10u, size);
    (void)race_parameter_pack(h, buffer);
    gt_hvalue_new_mblob_00240d9c(&result, buffer, size, 1);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
