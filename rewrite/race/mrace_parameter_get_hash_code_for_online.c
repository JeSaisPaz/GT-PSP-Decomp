/* GT PSP EBOOT 0x00047B28 - mrace_parameter_get_hash_code_for_online. */
#include "race.h"

u32 mrace_parameter_get_hash_code_for_online(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    RaceParameterHandle *h;
    u64 hash;

    (void)argc;
    (void)argv;
    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    hash = race_parameter_hash_online(h);
    gt_hvalue_new_long_00259ee8(&result, gt_ptr_from_u32(0), (u32) hash, (u32) (hash >> 32));
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
