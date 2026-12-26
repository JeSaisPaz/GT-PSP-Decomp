/* GT PSP EBOOT 0x0002F454 - morganizer_extract_race_parameter_from_game_world. */
#include "race.h"

void morganizer_extract_race_parameter_from_game_world(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue result;
    RaceParameterStorage storage;
    void *root;
    void *info;
    const void *source;

    (void)ctx;
    (void)argc;
    (void)argv;
    race_parameter_local_init_000d25dc(&storage);
    root = network_game_info_root_00305314();
    info = network_game_info_shift_0030580c(root);
    source = network_game_info_race_parameter_00304ac0(info);
    race_parameter_local_copy_000d1108(&storage, source);
    gt_hvalue_new_mrace_parameter_00044db8(&result, &storage.handle);
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    gt_hvalue_release(&result);
    race_parameter_local_destroy_000d1cf0(&storage);
}
