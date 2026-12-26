/* GT PSP EBOOT 0x00021960 - mrace_operator_load_ghost_replay. */
#include "race.h"

void mrace_operator_load_ghost_replay(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue self;
    GtHValue replay_info;
    GtHValue result;
    RaceOperatorHandle *h;
    const void *data;
    u32 info_field;
    u32 size;
    s32 mode;
    u8 ok;

    if (argc <= 2)
        return;
    adhoc_as_class_000208e4(&self, ctx);
    if (GT_LOAD_P(GtHObject, self.object) == 0)
        gt_hvalue_throw(s_MRaceOperator_00495b4c);
    h = GT_LOAD_P(RaceOperatorHandle, ((MRaceOperator *)GT_LOAD_P(GtHObject, self.object))->handle);
    gt_hvalue_release(&self);
    if (GT_LOAD_P(GtHObject, argv[0]) == 0)
        gt_hvalue_throw(s_HObject_00495b24);
    mode = GT_LOAD_FN(GtFn_GtHObjectVtbl_to_int, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[0])->vtbl)->to_int)(GT_LOAD_P(GtHObject, argv[0]));
    mreplay_info_from_arg_0003d8b4(&replay_info, argv + 1);
    if (GT_LOAD_P(GtHObject, replay_info.object) == 0)
        gt_hvalue_throw(s_MReplayInfo_00496174);
    info_field = mreplay_info_field_0003d77c(GT_LOAD_P(GtHObject, replay_info.object));
    if (GT_LOAD_P(GtHObject, argv[2]) == 0)
        gt_hvalue_throw(s_HObject_00495b24);
    data = GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_data, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[2])->vtbl)->binary_data)(GT_LOAD_P(GtHObject, argv[2]), 0);
    if (GT_LOAD_P(GtHObject, argv[2]) == 0)
        gt_hvalue_throw(s_HObject_00495b24);
    size = GT_LOAD_FN(GtFn_GtHObjectVtbl_binary_size, GT_LOAD_P(const GtHObjectVtbl, GT_LOAD_P(GtHObject, argv[2])->vtbl)->binary_size)(GT_LOAD_P(GtHObject, argv[2]));
    ok = race_operator_load_ghost_replay_00058cdc(h, mode, gt_ptr_from_u32(info_field), data, size);
    gt_hvalue_release(&replay_info);
    gt_hvalue_new_bool_00293a6c(&result, ok);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
}
