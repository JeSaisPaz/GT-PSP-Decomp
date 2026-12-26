/* GT PSP EBOOT 0x00218ECC - synchronous savedata load request. */
#include "save.h"

s32 save_load_sync(GtSaveUtilInstance *self, u32 mode, const GtSaveLoadArgs *data,
                   void *file_list, u32 *out_size, u32 bind_check_word)
{
    u8 bind_check = (u8) bind_check_word;
    s32 rc;

    save_param_init(&self->param);
    self->param.mode = (s32)mode;
    FUN_00378830(self->param.game_name, GT_LOAD_P(const void, data->game_name), 0xD);
    FUN_00378830(self->param.save_name, GT_LOAD_P(const void, data->save_name), 0x14);
    GT_STORE_P(self->param.save_name_list , (char (*)[20])file_list);
    FUN_00378830(self->param.file_name, GT_LOAD_P(const void, data->file_name), 0xD);
    GT_STORE_P(self->param.data_buf , GT_LOAD_P(void, data->data_buf));
    self->param.data_buf_size = data->data_buf_size;
    memcpy(self->param.key, gt_save_game_key_0048a450, 16);
    self->param.secure_version = 0;

    save_thread_start_ptr(&self->thread, &self->param);
    while (save_thread_by_ptr(&self->thread) != 0)
        GT_POLL();

    rc = save_result_code(self);
    if (rc == 0) {
        if (bind_check != 0 && self->param.data_size != 30000u) {
            if ((self->param.bind & 3) != 1) {
                *out_size = 0;
                return 0xE;
            }
            rc = 0;
        }
        *out_size = self->param.data_size;
    } else {
        *out_size = 0;
    }
    return rc;
}
