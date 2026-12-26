/* GT PSP EBOOT 0x00046D3C - mrace_parameter_packet_timeout_interval. */
#include "race.h"

void mrace_parameter_packet_timeout_interval(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue result;
    RaceParameterHandle *h;
    u16 interval;
    u16 latency;
    u16 lag;
    s32 value;

    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    race_parameter_packet_timeouts(h, &interval, &latency, &lag);
    if (argc < 1) {
        gt_hvalue_new_int(&result, (s32)interval);
        if (out != &result)
            gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
        gt_hvalue_release(&result);
    } else {
        if (GT_LOAD_P(GtHObject, argv[0]) == 0)
            gt_hvalue_throw(s_HObject_00498b80);
        value = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
        interval = (u16)value;
        race_parameter_set_packet_timeouts(h, interval, latency, lag);
    }
}
