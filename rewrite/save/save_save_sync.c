/* GT PSP EBOOT 0x0021907C - synchronous savedata save request. */
#include "save.h"

s32 save_save_sync(GtSaveUtilInstance *self, u32 mode, const GtSaveSyncArgs *data,
                   const GtSaveFileArgs *files, void *name_list)
{
    SceUtilitySavedataFileData new_data_file;
    u8 ms_free[0x14];
    u32 utility[7];
    u8 ms_data[0x40];
    s32 rc;

    memset(ms_free, 0, sizeof(ms_free));
    memset(utility, 0, sizeof(utility));
    memset(ms_data, 0, sizeof(ms_data));
    memset(&new_data_file, 0, sizeof(new_data_file));

    save_param_init(&self->param);
    self->param.mode = (s32)mode;
    self->param.overwrite = 0;
    FUN_00378830(self->param.game_name, GT_LOAD_P(const void, data->game_name), 0xD);
    FUN_00378830(self->param.save_name, GT_LOAD_P(const void, data->save_name), 0x14);
    GT_STORE_P(self->param.save_name_list , (char (*)[20])name_list);
    FUN_00378830(self->param.file_name, GT_LOAD_P(const void, data->file_name), 0xD);
    GT_STORE_P(self->param.data_buf , GT_LOAD_P(void, data->data_buf));
    self->param.data_buf_size = data->data_buf_size;
    self->param.data_size = data->data_buf_size;
    FUN_00378830(self->param.sfo.title, GT_LOAD_P(const void, data->sfo_title), 0x80);
    FUN_00378830(self->param.sfo.savedata_title, GT_LOAD_P(const void, data->sfo_savedata_title), 0x80);
    FUN_00378830(self->param.sfo.detail, GT_LOAD_P(const void, data->sfo_detail), 0x400);
    self->param.sfo.parental_level = data->parental_level;
    self->param.sfo.unknown[0] = 6;

    GT_STORE_P(self->param.icon0.buf , GT_LOAD_P(void, files->icon0_buf));
    self->param.icon0.buf_size = files->icon0_size;
    self->param.icon0.size = files->icon0_size;
    GT_STORE_P(self->param.icon1.buf , GT_LOAD_P(void, files->icon1_buf));
    self->param.icon1.buf_size = files->icon1_size;
    self->param.icon1.size = files->icon1_size;
    GT_STORE_P(self->param.pic1.buf , GT_LOAD_P(void, files->pic1_buf));
    self->param.pic1.buf_size = files->pic1_size;
    self->param.pic1.size = files->pic1_size;
    GT_STORE_P(self->param.snd0.buf , GT_LOAD_P(void, files->snd0_buf));
    self->param.snd0.buf_size = files->snd0_size;
    self->param.snd0.size = files->snd0_size;

    GT_STORE_P(new_data_file.buf , GT_LOAD_P(void, files->icon0_buf));
    new_data_file.buf_size = files->icon0_size;
    new_data_file.size = files->icon0_size;
    GT_STORE_P(self->param.new_data , &new_data_file);
    memcpy(self->param.key, gt_save_game_key_0048a450, 16);
    self->param.secure_version = 0;

    if (mode == 8) {
        GT_STORE_P(self->param.ms_free , ms_free);
        GT_STORE_P(self->param.ms_data , ms_data);
        FUN_00378830(ms_data, GT_LOAD_P(const void, data->game_name), 0xD);
        FUN_00378830(ms_data + 0x10, GT_LOAD_P(const void, data->save_name), 0x14);
        GT_STORE_P(self->param.utility_data , utility);

        save_thread_start_ptr(&self->thread, &self->param);
        while (save_thread_by_ptr(&self->thread) != 0)
        GT_POLL();
        rc = save_result_code(self);
        if (rc == 3) {
            self->need_size_kb = (u32)utility[4];
        } else {
            u32 ms_data_word;
            u32 ms_free_word;
            memcpy(&ms_data_word, ms_data + 0x28, sizeof(ms_data_word));
            memcpy(&ms_free_word, ms_free + 8, sizeof(ms_free_word));
            self->need_size_kb = (utility[1] - ms_data_word) - ms_free_word;
        }
        return (s32)self->need_size_kb;
    }

    save_thread_start_ptr(&self->thread, &self->param);
    while (save_thread_by_ptr(&self->thread) != 0)
        GT_POLL();
    return save_result_code(self);
}
