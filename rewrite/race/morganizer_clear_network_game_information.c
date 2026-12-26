/* GT PSP EBOOT 0x00025320 - morganizer_clear_network_game_information. */
#include "race.h"

void morganizer_clear_network_game_information(GtHValue *out, GtAdhocContext *ctx, s32 argc, GT_PTR32(GtHObject) *argv)
{
    void *game_info;

    (void)out;
    (void)ctx;
    (void)argc;
    (void)argv;
    game_info = network_game_info_shift_0030580c(network_game_info_root_00305314());
    network_game_info_clear_00304ae0(game_info);
}
