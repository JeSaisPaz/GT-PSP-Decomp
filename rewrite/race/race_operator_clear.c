/* GT PSP EBOOT 0x000583C8 - race_operator_clear. */
#include "race.h"

u32 race_operator_clear(RaceOperatorHandle *h)
{
    RaceOperatorData *data = GT_LOAD_P(RaceOperatorData, h->data);
    RaceOperatorPair *pair;
    s32 i;

    race_operator_lock_003304e0(&h->lock);
    data->slot_count = 0;
    data->unk_08 = 0;
    data->window_max = 1;
    data->expand_memory = 0;
    data->replay_mode = 0;
    data->replay_flag_15 = 0;
    data->theater = 0;
    data->with_ghost = 0;
    data->representative_slot_id = -1;
    data->has_race_build = 0;
    data->personal_id_high = 0xffffffffu;
    data->personal_id_low = 0xffffffffu;
    race_parameter_release_000d1afc(GT_LOAD_P(RaceParameterHandle, data->race_parameter));
    game_condition_release_0009006c(GT_LOAD_P(void, data->game_condition));
    gadget_condition_release_0008fd08(GT_LOAD_P(void, data->gadget_condition));
    race_build_parameter_release_000d03e4(GT_LOAD_P(void, data->race_build_parameter));
    pair = GT_LOAD_P(RaceOperatorPair, data->unk_78);
    if (pair != 0) {
        RaceOperatorPairOwner *owner = GT_LOAD_P(RaceOperatorPairOwner, pair->owner);
        if (owner != 0) {
            GT_LOAD_FN(GtFn_RaceOperatorPairOwnerVtbl_release, GT_LOAD_P(const RaceOperatorPairOwnerVtbl, owner->vtbl)->release)(owner, GT_LOAD_P(void, pair->value));
            GT_STORE_P(pair->owner , 0);
            GT_STORE_P(pair->value , 0);
        }
        gt_guest_free_00360654(pair);
        GT_STORE_P(data->unk_78 , 0);
    }
    for (i = 0; i < 4; i++)
        race_operator_slot_reset_000595e0(&GT_LOAD_P(RaceOperatorSlot, data->slots)[i]);
    data->f_1c = -1;
    data->f_20 = -1;
    return race_operator_unlock_0033057c(&h->lock);
}
