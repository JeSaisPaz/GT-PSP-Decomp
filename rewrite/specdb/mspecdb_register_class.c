/* GT PSP EBOOT 0x000364d8 - Create the MSpecDB HModule and register its constants and methods. */
/* gt-local-literal: method table read locally; method names are EBOOT data addresses */
#include "specdb.h"

extern const char s_MSpecDB_00497d74[];
extern const char s_HModule_00497d7c[];
extern const char s_NO_CODE64_00497d84[];
extern const char s_NO_CODE32_00497d90[];
extern const char s_method_names_00497d9c[];
#define EBOOT_METHOD_NAME(addr) (s_method_names_00497d9c + ((addr) - 0x00497d9c))

typedef struct GtSpecDbMethodReg {
    const char *name;
    void *fn;
} GtSpecDbMethodReg;

u32 *mspecdb_register_class(u32 *ret)
{
    static const GtSpecDbMethodReg methods[] = {
        { EBOOT_METHOD_NAME(0x497d9c), mspecdb_get_data_version },
        { EBOOT_METHOD_NAME(0x497dac), mspecdb_get_data_dir },
        { EBOOT_METHOD_NAME(0x497db8), mspecdb_get_version_dir },
        { EBOOT_METHOD_NAME(0x497dc8), mspecdb_initialize },
        { EBOOT_METHOD_NAME(0x497dd4), mspecdb_finalize },
        { EBOOT_METHOD_NAME(0x497de0), mspecdb_is_exist_id },
        { EBOOT_METHOD_NAME(0x497dec), mspecdb_get_car_label_list },
        { EBOOT_METHOD_NAME(0x497dfc), mspecdb_get_car_label_list_by_tuner_label },
        { EBOOT_METHOD_NAME(0x497e18), mspecdb_get_car_label },
        { EBOOT_METHOD_NAME(0x497e24), mspecdb_get_car_label_count },
        { EBOOT_METHOD_NAME(0x497e38), mspecdb_get_car_label_by_index },
        { EBOOT_METHOD_NAME(0x497e4c), mspecdb_get_car_code_list },
        { EBOOT_METHOD_NAME(0x497e5c), mspecdb_get_car_code },
        { EBOOT_METHOD_NAME(0x497e68), mspecdb_get_car_code_by_index },
        { EBOOT_METHOD_NAME(0x497e7c), mspecdb_get_car_name },
        { EBOOT_METHOD_NAME(0x497e88), mspecdb_get_car_short_name },
        { EBOOT_METHOD_NAME(0x497e98), mspecdb_get_car_variation },
        { EBOOT_METHOD_NAME(0x497ea8), mspecdb_get_car_color_name },
        { EBOOT_METHOD_NAME(0x497eb8), mspecdb_get_car_color_rgb },
        { EBOOT_METHOD_NAME(0x497ec8), mspecdb_get_car_drivetrain },
        { EBOOT_METHOD_NAME(0x497edc), mspecdb_can_show_catalog_ps },
        { EBOOT_METHOD_NAME(0x497ef0), mspecdb_get_car_catalog_ps },
        { EBOOT_METHOD_NAME(0x497f00), mspecdb_get_car_catalog_ps_rpm },
        { EBOOT_METHOD_NAME(0x497f14), mspecdb_get_car_catalog_tq },
        { EBOOT_METHOD_NAME(0x497f24), mspecdb_get_car_catalog_tq_rpm },
        { EBOOT_METHOD_NAME(0x497f38), mspecdb_get_car_catalog_ms },
        { EBOOT_METHOD_NAME(0x497f48), mspecdb_get_car_catalog_length },
        { EBOOT_METHOD_NAME(0x497f5c), mspecdb_get_car_catalog_height },
        { EBOOT_METHOD_NAME(0x497f70), mspecdb_get_car_catalog_width },
        { EBOOT_METHOD_NAME(0x497f84), mspecdb_get_car_catalog_displacement },
        { EBOOT_METHOD_NAME(0x497fa0), mspecdb_get_car_model_code },
        { EBOOT_METHOD_NAME(0x497fb0), mspecdb_get_car_variation_flag },
        { EBOOT_METHOD_NAME(0x497fc4), mspecdb_get_car_country },
        { EBOOT_METHOD_NAME(0x497fd4), mspecdb_get_car_year },
        { EBOOT_METHOD_NAME(0x497fe0), mspecdb_get_car_price },
        { EBOOT_METHOD_NAME(0x497fec), mspecdb_get_car_sell_price },
        { EBOOT_METHOD_NAME(0x497ffc), mspecdb_get_car_category },
        { EBOOT_METHOD_NAME(0x49800c), mspecdb_car_code_64 },
        { EBOOT_METHOD_NAME(0x498024), mspecdb_get_index_by_car_label },
        { EBOOT_METHOD_NAME(0x498038), mspecdb_get_index_by_car_code },
        { EBOOT_METHOD_NAME(0x49804c), mspecdb_get_index_by_course_code },
        { EBOOT_METHOD_NAME(0x498064), mspecdb_get_maker_code },
        { EBOOT_METHOD_NAME(0x498074), mspecdb_get_maker_label },
        { EBOOT_METHOD_NAME(0x498084), mspecdb_get_tuner_code },
        { EBOOT_METHOD_NAME(0x498094), mspecdb_get_tuner_label },
        { EBOOT_METHOD_NAME(0x4980a4), mspecdb_tuner_code_to_label },
        { EBOOT_METHOD_NAME(0x4980b8), mspecdb_tuner_label_to_code },
        { EBOOT_METHOD_NAME(0x4980cc), mspecdb_get_course_label_list },
        { EBOOT_METHOD_NAME(0x4980e0), mspecdb_get_course_label },
        { EBOOT_METHOD_NAME(0x4980f0), mspecdb_get_course_code_list },
        { EBOOT_METHOD_NAME(0x498104), mspecdb_get_course_code },
        { EBOOT_METHOD_NAME(0x498114), mspecdb_course_code_64 },
        { EBOOT_METHOD_NAME(0x498130), mspecdb_get_race_code },
        { EBOOT_METHOD_NAME(0x49813c), mspecdb_get_race_label },
        { EBOOT_METHOD_NAME(0x49814c), mspecdb_get_race_spec },
        { EBOOT_METHOD_NAME(0x498158), mspecdb_get_cars_in_raceset },
        { EBOOT_METHOD_NAME(0x49816c), mspecdb_create_cars_randomly },
        { EBOOT_METHOD_NAME(0x498180), mspecdb_get_course_in_raceset },
        { EBOOT_METHOD_NAME(0x498194), mspecdb_get_number_of_laps_in_raceset },
        { EBOOT_METHOD_NAME(0x4981b0), mspecdb_get_prize_in_raceset },
        { EBOOT_METHOD_NAME(0x4981c4), mspecdb_get_race_code_from_car },
        { EBOOT_METHOD_NAME(0x4981d8), mspecdb_get_opponent_cars },
        { EBOOT_METHOD_NAME(0x4981e8), mspecdb_get_course_max_entry },
        { EBOOT_METHOD_NAME(0x4981fc), mspecdb_get_course_condition },
        { EBOOT_METHOD_NAME(0x498210), mspecdb_find_car_code_by_engine_sound_id },
        { EBOOT_METHOD_NAME(0x49822c), mspecdb_load_menu_info },
        { EBOOT_METHOD_NAME(0x49823c), mspecdb_unload_menu_info },
        { EBOOT_METHOD_NAME(0x49824c), mspecdb_get_maker_label_list },
        { EBOOT_METHOD_NAME(0x498260), mspecdb_get_maker_label_list_pair },
        { EBOOT_METHOD_NAME(0x498278), mspecdb_get_maker_size },
        { EBOOT_METHOD_NAME(0x498288), mspecdb_get_tuner_id },
        { EBOOT_METHOD_NAME(0x498294), mspecdb_get_tuner_label_list },
        { EBOOT_METHOD_NAME(0x4982a8), mspecdb_get_tuner_label_list_pair },
        { EBOOT_METHOD_NAME(0x4982c0), mspecdb_get_tuner_index },
        { EBOOT_METHOD_NAME(0x4982d0), mspecdb_get_tuner_size },
        { EBOOT_METHOD_NAME(0x4982e0), mspecdb_get_code_hash },
        { EBOOT_METHOD_NAME(0x4982ec), mspecdb_check_generic_flag },
        { EBOOT_METHOD_NAME(0x498300), mspecdb_get_course_layout_count },
        { EBOOT_METHOD_NAME(0x498318), mspecdb_extract_table_number },
        { EBOOT_METHOD_NAME(0x49832c), mspecdb_extract_id },
        { EBOOT_METHOD_NAME(0x498338), mspecdb_get_maker_car_code_list },
        { EBOOT_METHOD_NAME(0x49834c), mspecdb_get_tuner_car_code_list },
        { EBOOT_METHOD_NAME(0x498360), mspecdb_get_tuner_car_label_list },
        { EBOOT_METHOD_NAME(0x498378), mspecdb_get_tuner_car_label_count },
        { EBOOT_METHOD_NAME(0x498390), mspecdb_can_run },
        { EBOOT_METHOD_NAME(0x498398), mspecdb_is_dirt }
    };
    void *name_holder GT_SLOT_INIT;
    void *module GT_SLOT_INIT;
    void *mod;
    u32 i;

    spec_vm_global_name(&name_holder, s_MSpecDB_00497d74);
    module = spec_vm_alloc(0x38, 4);
    spec_vm_class_init(module, &name_holder);
    spec_vm_assign_slot(ret, &module);
    spec_vm_global_name_release(&name_holder);

    mod = spec_ptr_read((const u8 *)ret);
    if (mod == NULL)
        spec_vm_assert(s_HModule_00497d7c);
    {
        void *obj GT_SLOT_INIT;
        spec_vm_int64_object(&obj, ~(u64)0);
        spec_vm_register_module(mod, s_NO_CODE64_00497d84, &obj);
        spec_vm_release_ref(&obj);
    }
    {
        void *obj GT_SLOT_INIT;
        spec_vm_int64_object(&obj, 0xffffffffull);
        spec_vm_register_module(mod, s_NO_CODE32_00497d90, &obj);
        spec_vm_release_ref(&obj);
    }
    for (i = 0; i < (u32)(sizeof(methods) / sizeof(methods[0])); i++)
        spec_vm_register_method(mod, methods[i].name, methods[i].fn);
    return ret;
}
