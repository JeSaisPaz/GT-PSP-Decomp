/* GT PSP EBOOT 0x0004465C - mrace_parameter_set_params_with_race_spec. */
#include "race.h"

void mrace_parameter_set_params_with_race_spec(GtHValue *out, GtAdhocContext *ctx, s32 argc,
                                               GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue spec_holder;
    GtHValue spec_from_arg;
    GtHValue name;
    RaceParameterHandle *h;
    GtHObject *arg;
    void *spec_class;
    void *str_class;
    void *core;
    u64 event_code;
    u64 spec_code;
    s32 i;
    u8 tag = 0;

    (void)out;
    if (argc <= 0)
        return;
    gt_hvalue_new_mrace_spec_000362f4(&spec_holder);
    arg = GT_LOAD_P(GtHObject, argv[0]);
    if (arg == 0)
        gt_hvalue_throw(s_HObject_00498b80);
    spec_class = mrace_spec_class_00034d64();
    if (gt_hobject_is_instance(arg, spec_class) != 0) {
        mrace_spec_from_arg_00034fbc(&spec_from_arg, argv);
        if (GT_LOAD_P(GtHObject, spec_from_arg.object) == 0)
            gt_hvalue_throw(s_MRaceSpec_00498fdc);
        core = mrace_spec_core_00034dc4(GT_LOAD_P(GtHObject, spec_from_arg.object));
        gt_hvalue_release(&spec_from_arg);
    }
    else {
        arg = GT_LOAD_P(GtHObject, argv[0]);
        if (arg == 0)
            gt_hvalue_throw(s_HObject_00498b80);
        str_class = gt_string_class_00267f34();
        if (gt_hobject_is_instance(arg, str_class) == 0) {
            if (GT_LOAD_P(GtHObject, spec_holder.object) == 0)
                gt_hvalue_throw(s_MRaceSpec_00498fdc);
            arg = GT_LOAD_P(GtHObject, argv[0]);
            if (arg == 0)
                gt_hvalue_throw(s_HObject_00498b80);
            spec_code = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_long, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_long)(arg);
            mrace_spec_reset_from_self_00034e68(GT_LOAD_P(GtHObject, spec_holder.object), 0, (u32) spec_code, (u32) (spec_code >> 32));
        }
        else {
            arg = GT_LOAD_P(GtHObject, argv[0]);
            if (arg == 0)
                gt_hvalue_throw(s_HObject_00498b80);
            GT_LOAD_FN(GtFn_GtHObjectVtbl_to_string, GT_LOAD_P(const GtHObjectVtbl, arg->vtbl)->to_string)(&name, arg);
            if (GT_LOAD_P(GtHObject, spec_holder.object) == 0)
                gt_hvalue_throw(s_MRaceSpec_00498fdc);
            mrace_spec_assign_text_00034e28(GT_LOAD_P(GtHObject, spec_holder.object), GT_LOAD_P(GtHObject, name.object));
            gt_hstring_release_object(GT_LOAD_P(GtHObject, name.object), &tag);
        }
        if (GT_LOAD_P(GtHObject, spec_holder.object) == 0)
            gt_hvalue_throw(s_MRaceSpec_00498fdc);
        core = mrace_spec_core_00034dc4(GT_LOAD_P(GtHObject, spec_holder.object));
    }
    adhoc_as_class_00043008(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceParameter_00498bbc);
    h = core_accessors_00042e50((MRaceParameter *)GT_LOAD_P(GtHObject, self.object));
    gt_hvalue_release(&self);
    race_parameter_set_start_type(h, mrace_spec_start_type_0012d718(core));
    race_parameter_set_complete_type(h, mrace_spec_complete_type_0012d6f4(core));
    if (race_parameter_complete_type(h) == 1)
        race_parameter_set_race_type(h, 1);
    else
        race_parameter_set_race_type(h, 0);
    race_parameter_set_race_limit_laps(h, mrace_spec_race_limit_laps_0012d790(core));
    race_parameter_set_race_limit_minute(h, mrace_spec_race_limit_minute_0012d6d0(core));
    event_code = mrace_spec_field_10_0012d970(core);
    race_parameter_set_event_code_000d1ed0(h, 0, (u32) event_code, (u32) (event_code >> 32), 0);
    race_parameter_set_over_entry_max(h, mrace_spec_entry_max_0012d784(core));
    race_parameter_set_racers_max(h, mrace_spec_entry_max_0012d784(core));
    race_parameter_set_penalty_level(h, mrace_spec_penalty_level_0012d70c(core));
    for (i = 0; i < 4; i++) {
        race_parameter_set_launch_speed(h, (u32)i, mrace_spec_launch_speed_0012dadc(core, (u32)i));
        race_parameter_set_launch_position(h, (u32)i,
                                           mrace_spec_launch_position_0012dafc(core, (u32)i));
    }
    race_parameter_set_boost_param0(h, 0, mrace_spec_boost_param0_a_0012d820(core));
    race_parameter_set_boost_param1(h, 0, mrace_spec_boost_param1_a_0012d82c(core));
    race_parameter_set_boost_param2(h, 0, mrace_spec_boost_param2_a_0012d838(core));
    race_parameter_set_boost_param0(h, 1, mrace_spec_boost_param0_b_0012d85c(core));
    race_parameter_set_boost_param1(h, 1, mrace_spec_boost_param1_b_0012d844(core));
    race_parameter_set_boost_param2(h, 1, mrace_spec_boost_param2_b_0012d850(core));
    gt_hvalue_release(&spec_holder);
}
