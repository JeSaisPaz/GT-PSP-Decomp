/* GT PSP EBOOT 0x00057E34 - race_operator_set_replay_mode. */
#include "race.h"

void race_operator_set_replay_mode(RaceOperatorHandle *h, u32 mode_word)
{
    RaceOperatorData *data = GT_LOAD_P(RaceOperatorData, h->data);
    u8 mode = (u8)mode_word;

    GT_STORE_P(data->unk_78 , 0);
    data->replay_mode = mode;
    if (mode == 0) {
        data->theater = 0;
        return;
    }
    data->theater = 1;
    data->replay_flag_15 = 0;
}
