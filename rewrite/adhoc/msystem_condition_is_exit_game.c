/* GT PSP EBOOT 0x00225540 - MSystemCondition.IsExitGame native. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#include "adhoc.h"

void adhoc_msystem_condition_is_exit_game(GT_PTR32(GtAdhocObject) *result)
{
    u32 exit_game;

    exit_game = gt_system_is_exit_game_00316844();
    gt_ad_hoc_return_int(result, exit_game);
}
