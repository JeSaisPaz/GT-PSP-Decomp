/* GT PSP EBOOT 0x0002CBA4 - morganizer_has_valid_network_game_information. */
#include "race.h"

u32 morganizer_has_valid_network_game_information(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    GtHValue result;
    void *game_info;

    (void)ctx;
    (void)argc;
    (void)argv;
    game_info = network_game_info_shift_0030580c(network_game_info_root_00305314());
    gt_hvalue_new_bool_00293a6c(&result, network_game_info_valid_003049ec(game_info));
    if (out != &result)
        gt_hvalue_assign(out, GT_LOAD_P(GtHObject, result.object));
    return gt_hvalue_release(&result);
}
