/* GT PSP EBOOT 0x00219398 - synchronous savedata delete request. */
#include "save.h"

s32 save_delete_sync(GtSaveUtilInstance *self, u32 mode, const GtSaveLoadArgs *data,
                     void *name_list)
{
    save_param_init(&self->param);
    self->param.mode = (s32)mode;
    if (data != 0) {
        FUN_00378830(self->param.game_name, GT_LOAD_P(const void, data->game_name), 0xD);
        FUN_00378830(self->param.save_name, GT_LOAD_P(const void, data->save_name), 0x14);
    }
    GT_STORE_P(self->param.save_name_list , (char (*)[20])name_list);

    save_thread_start_ptr(&self->thread, &self->param);
    while (save_thread_by_ptr(&self->thread) != 0)
        GT_POLL();
    return save_result_code(self);
}
