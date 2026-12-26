/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 4u st helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef GT_R4U_ST_H
#define GT_R4U_ST_H
#include "../include/gt_types.h"

typedef void (*R4uCode)(void);

typedef struct R4uObj_0024f3cc_value R4uObj_0024f3cc_value;
typedef struct R4uObj_0024f3cc_ptr R4uObj_0024f3cc_ptr;
typedef struct R4uObj_0024f45c_value R4uObj_0024f45c_value;
typedef struct R4uObj_0024f45c_tmp R4uObj_0024f45c_tmp;
typedef struct R4uObj_0024f45c_ptr R4uObj_0024f45c_ptr;
typedef struct R4uObj_0024f5a4_value R4uObj_0024f5a4_value;
typedef struct R4uObj_0024f5a4_ptr R4uObj_0024f5a4_ptr;
typedef struct R4uObj_0024f5a4_tmp3 R4uObj_0024f5a4_tmp3;
typedef struct R4uObjNest_0024f5a4_1 R4uObjNest_0024f5a4_1;
typedef struct R4uObj_0024f814_object4 R4uObj_0024f814_object4;
typedef struct R4uObj_0024f814_ptr2 R4uObj_0024f814_ptr2;
typedef struct R4uObj_0024f9ac_obj1 R4uObj_0024f9ac_obj1;
typedef struct R4uObj_0024f9ac_value R4uObj_0024f9ac_value;
typedef struct R4uObj_0024f9ac_tmp4 R4uObj_0024f9ac_tmp4;
typedef struct R4uObj_0024f9ac_tmp R4uObj_0024f9ac_tmp;
typedef struct R4uObj_0024f9ac_ptr R4uObj_0024f9ac_ptr;
typedef struct R4uObj_0024fc58_obj1 R4uObj_0024fc58_obj1;
typedef struct R4uObj_0024fc58_object4 R4uObj_0024fc58_object4;
typedef struct R4uObj_0024fc58_ptr R4uObj_0024fc58_ptr;
typedef struct R4uObj_0024fd4c_object R4uObj_0024fd4c_object;
typedef struct R4uObj_0024feb0_value R4uObj_0024feb0_value;
typedef struct R4uObj_0024feb0_tmp3 R4uObj_0024feb0_tmp3;
typedef struct R4uObj_0024feb0_tmp R4uObj_0024feb0_tmp;
typedef struct R4uObj_0024feb0_tmp4 R4uObj_0024feb0_tmp4;
typedef struct R4uObj_0024feb0_ptr R4uObj_0024feb0_ptr;
typedef struct R4uObj_00250718_value R4uObj_00250718_value;
typedef struct R4uObj_00250718_tmp4 R4uObj_00250718_tmp4;
typedef struct R4uObj_00250718_tmp R4uObj_00250718_tmp;
typedef struct R4uObj_00250718_value2 R4uObj_00250718_value2;
typedef struct R4uObjNest_00250718_1 R4uObjNest_00250718_1;
typedef struct R4uObj_00250830_tmp R4uObj_00250830_tmp;
typedef struct R4uObj_00250830_tmp2 R4uObj_00250830_tmp2;
typedef struct R4uObj_00250830_value3 R4uObj_00250830_value3;
typedef struct R4uObjNest_00250830_1 R4uObjNest_00250830_1;
typedef struct R4uObj_00250958_tmp R4uObj_00250958_tmp;
typedef struct R4uObj_00250958_tmp2 R4uObj_00250958_tmp2;
typedef struct R4uObj_00250958_value2 R4uObj_00250958_value2;
typedef struct R4uObjNest_00250958_1 R4uObjNest_00250958_1;
typedef struct R4uObj_00250a58_tmp R4uObj_00250a58_tmp;
typedef struct R4uObj_00250a58_tmp2 R4uObj_00250a58_tmp2;
typedef struct R4uObj_00250a58_value3 R4uObj_00250a58_value3;
typedef struct R4uObjNest_00250a58_1 R4uObjNest_00250a58_1;
typedef struct R4uObj_00250ed4_object R4uObj_00250ed4_object;
typedef struct R4uObj_00250f3c_object R4uObj_00250f3c_object;
typedef struct R4uObj_00251058_object R4uObj_00251058_object;
typedef struct R4uObj_002510a0_object R4uObj_002510a0_object;
typedef struct R4uObj_002510e8_object R4uObj_002510e8_object;
typedef struct R4uObj_00251420_value2 R4uObj_00251420_value2;
typedef struct R4uObj_00251420_value3 R4uObj_00251420_value3;
typedef struct R4uObj_00251420_tmp R4uObj_00251420_tmp;
typedef struct R4uObj_002515f0_ptr R4uObj_002515f0_ptr;
typedef struct R4uObj_00251690_value2 R4uObj_00251690_value2;
typedef struct R4uObj_00251690_value3 R4uObj_00251690_value3;
typedef struct R4uObjNest_00251690_1 R4uObjNest_00251690_1;
typedef struct R4uObj_00251774_object R4uObj_00251774_object;
typedef struct R4uObj_00251984_object2 R4uObj_00251984_object2;
typedef struct R4uObj_00251ad0_value3 R4uObj_00251ad0_value3;
typedef struct R4uObj_00251ad0_tmp R4uObj_00251ad0_tmp;
typedef struct R4uObj_00251b48_value2 R4uObj_00251b48_value2;
typedef struct R4uObj_00251b48_tmp R4uObj_00251b48_tmp;
typedef struct R4uObj_00251b48_object3 R4uObj_00251b48_object3;
typedef struct R4uObj_00251bb8_object R4uObj_00251bb8_object;
typedef struct R4uObj_0025229c_value R4uObj_0025229c_value;
typedef struct R4uObj_0025229c_ptr R4uObj_0025229c_ptr;
typedef struct R4uObj_002522f0_value2 R4uObj_002522f0_value2;
typedef struct R4uObj_002522f0_ptr R4uObj_002522f0_ptr;
typedef struct R4uObj_00252358_value R4uObj_00252358_value;
typedef struct R4uObj_00252358_ptr R4uObj_00252358_ptr;
typedef struct R4uObj_002523e8_value2 R4uObj_002523e8_value2;
typedef struct R4uObj_002523e8_ptr R4uObj_002523e8_ptr;
typedef struct R4uObj_00252450_value2 R4uObj_00252450_value2;
typedef struct R4uObj_00252450_ptr R4uObj_00252450_ptr;
typedef struct R4uObj_002524c0_value R4uObj_002524c0_value;
typedef struct R4uObj_002524c0_ptr R4uObj_002524c0_ptr;
typedef struct R4uObj_00252504_value2 R4uObj_00252504_value2;
typedef struct R4uObj_00252504_ptr R4uObj_00252504_ptr;
typedef struct R4uObj_0025257c_value R4uObj_0025257c_value;
typedef struct R4uObj_0025257c_ptr R4uObj_0025257c_ptr;
typedef struct R4uObj_002525c0_value R4uObj_002525c0_value;
typedef struct R4uObj_002525c0_ptr R4uObj_002525c0_ptr;
typedef struct R4uObj_00252630_value2 R4uObj_00252630_value2;
typedef struct R4uObj_00252630_ptr R4uObj_00252630_ptr;
typedef struct R4uObj_002526a8_value R4uObj_002526a8_value;
typedef struct R4uObj_002526a8_ptr R4uObj_002526a8_ptr;
typedef struct R4uObj_0025270c_value R4uObj_0025270c_value;
typedef struct R4uObj_0025270c_ptr R4uObj_0025270c_ptr;
typedef struct R4uObj_00252784_value2 R4uObj_00252784_value2;
typedef struct R4uObj_00252784_ptr R4uObj_00252784_ptr;
typedef struct R4uObj_00252824_value R4uObj_00252824_value;
typedef struct R4uObj_00252824_ptr R4uObj_00252824_ptr;
typedef struct R4uObj_00252884_value2 R4uObj_00252884_value2;
typedef struct R4uObj_00252884_ptr R4uObj_00252884_ptr;
typedef struct R4uObj_002528ec_value R4uObj_002528ec_value;
typedef struct R4uObj_002528ec_ptr R4uObj_002528ec_ptr;
typedef struct R4uObj_00252974_value R4uObj_00252974_value;
typedef struct R4uObj_00252974_ptr R4uObj_00252974_ptr;
typedef struct R4uObj_00252a24_obj1 R4uObj_00252a24_obj1;
typedef struct R4uObj_00252a24_object2 R4uObj_00252a24_object2;
typedef struct R4uObj_00252bd4_object2 R4uObj_00252bd4_object2;
typedef struct R4uObj_00252bd4_object3 R4uObj_00252bd4_object3;
typedef struct R4uObj_00252bd4_ptr R4uObj_00252bd4_ptr;
typedef struct R4uObj_00252cd8_object R4uObj_00252cd8_object;
typedef struct R4uObj_00252cd8_object2 R4uObj_00252cd8_object2;
typedef struct R4uObj_00252cd8_ptr R4uObj_00252cd8_ptr;
typedef struct R4uObj_00252ddc_value R4uObj_00252ddc_value;
typedef struct R4uObj_00252ddc_object2 R4uObj_00252ddc_object2;
typedef struct R4uObj_00252ddc_ptr R4uObj_00252ddc_ptr;
typedef struct R4uObj_00252e8c_object3 R4uObj_00252e8c_object3;
typedef struct R4uObj_00252e8c_ptr R4uObj_00252e8c_ptr;
typedef struct R4uObj_00252f08_object2 R4uObj_00252f08_object2;
typedef struct R4uObj_00252f08_ptr R4uObj_00252f08_ptr;
typedef struct R4uObj_00252f80_value2 R4uObj_00252f80_value2;
typedef struct R4uObj_00252f80_object3 R4uObj_00252f80_object3;
typedef struct R4uObj_00252f80_ptr2 R4uObj_00252f80_ptr2;
typedef struct R4uObj_00252f80_ptr R4uObj_00252f80_ptr;
typedef struct R4uObj_00253034_obj1 R4uObj_00253034_obj1;
typedef struct R4uObj_00253034_object R4uObj_00253034_object;
typedef struct R4uObj_002530c0_obj1 R4uObj_002530c0_obj1;
typedef struct R4uObj_002530c0_object R4uObj_002530c0_object;
typedef struct R4uObj_0025314c_obj1 R4uObj_0025314c_obj1;
typedef struct R4uObj_0025314c_object R4uObj_0025314c_object;
typedef struct R4uObj_002531d8_obj1 R4uObj_002531d8_obj1;
typedef struct R4uObj_002531d8_object R4uObj_002531d8_object;
typedef struct R4uObj_00253264_obj1 R4uObj_00253264_obj1;
typedef struct R4uObj_00253264_object R4uObj_00253264_object;
typedef struct R4uObj_00253304_obj1 R4uObj_00253304_obj1;
typedef struct R4uObj_00253304_object R4uObj_00253304_object;
typedef struct R4uObj_00253390_obj1 R4uObj_00253390_obj1;
typedef struct R4uObj_00253390_object R4uObj_00253390_object;
typedef struct R4uObj_0025341c_obj1 R4uObj_0025341c_obj1;
typedef struct R4uObj_0025341c_object R4uObj_0025341c_object;
typedef struct R4uObj_002534a8_obj1 R4uObj_002534a8_obj1;
typedef struct R4uObj_002534a8_object R4uObj_002534a8_object;
typedef struct R4uObj_00253548_obj1 R4uObj_00253548_obj1;
typedef struct R4uObj_00253548_object R4uObj_00253548_object;
typedef struct R4uObj_002535dc_obj1 R4uObj_002535dc_obj1;
typedef struct R4uObj_002535dc_object R4uObj_002535dc_object;
typedef struct R4uObj_0025367c_obj1 R4uObj_0025367c_obj1;
typedef struct R4uObj_0025367c_object2 R4uObj_0025367c_object2;
typedef struct R4uObj_00253714_object R4uObj_00253714_object;
typedef struct R4uObj_00253784_object R4uObj_00253784_object;
typedef struct R4uObj_00253894_object4 R4uObj_00253894_object4;
typedef struct R4uObj_00253894_ptr R4uObj_00253894_ptr;
typedef struct R4uObj_00253930_object4 R4uObj_00253930_object4;
typedef struct R4uObj_00253930_ptr R4uObj_00253930_ptr;
typedef struct R4uObj_002539fc_value R4uObj_002539fc_value;
typedef struct R4uObj_00253bd4_object4 R4uObj_00253bd4_object4;
typedef struct R4uObj_00253bd4_ptr R4uObj_00253bd4_ptr;
typedef struct R4uObj_00253cb0_object4 R4uObj_00253cb0_object4;
typedef struct R4uObj_00253cb0_ptr R4uObj_00253cb0_ptr;
typedef struct R4uObj_00253e50_obj1 R4uObj_00253e50_obj1;
typedef struct R4uObj_00253fd4_object R4uObj_00253fd4_object;
typedef struct R4uObj_00254014_object R4uObj_00254014_object;
typedef struct R4uObj_00254054_object R4uObj_00254054_object;
typedef struct R4uObj_002540a4_object R4uObj_002540a4_object;
typedef struct R4uObj_002540a4_tmp2 R4uObj_002540a4_tmp2;
typedef struct R4uObj_00254118_object R4uObj_00254118_object;
typedef struct R4uObj_00254394_object R4uObj_00254394_object;
typedef struct R4uObj_00254394_object2 R4uObj_00254394_object2;
typedef struct R4uObj_00254394_ptr R4uObj_00254394_ptr;
typedef struct R4uObj_00254518_value R4uObj_00254518_value;
typedef struct R4uObj_00254518_ptr R4uObj_00254518_ptr;
typedef struct R4uObj_00254564_value R4uObj_00254564_value;
typedef struct R4uObj_00254564_tmp R4uObj_00254564_tmp;
typedef struct R4uObj_00254564_ptr R4uObj_00254564_ptr;
typedef struct R4uObj_00254634_value R4uObj_00254634_value;
typedef struct R4uObj_00254634_ptr R4uObj_00254634_ptr;
typedef struct R4uObjNest_00254634_1 R4uObjNest_00254634_1;
typedef struct R4uObj_00254794_value R4uObj_00254794_value;
typedef struct R4uObj_00254794_ptr R4uObj_00254794_ptr;
typedef struct R4uObjNest_00254794_1 R4uObjNest_00254794_1;
typedef struct R4uObj_00254928_value R4uObj_00254928_value;
typedef struct R4uObj_00254928_ptr R4uObj_00254928_ptr;
typedef struct R4uObj_00254bb8_value R4uObj_00254bb8_value;
typedef struct R4uObj_00254c2c_ptr R4uObj_00254c2c_ptr;
typedef struct R4uObj_00254ce8_object R4uObj_00254ce8_object;
typedef struct R4uObj_00254e68_value2 R4uObj_00254e68_value2;
typedef struct R4uObj_00254e68_tmp R4uObj_00254e68_tmp;
typedef struct R4uObj_00254e68_object3 R4uObj_00254e68_object3;
typedef struct R4uObj_00254fc8_value2 R4uObj_00254fc8_value2;
typedef struct R4uObj_00254fc8_tmp R4uObj_00254fc8_tmp;
typedef struct R4uObj_00255014_ptr R4uObj_00255014_ptr;
typedef struct R4uObj_0025526c_object2 R4uObj_0025526c_object2;
typedef struct R4uObj_002553b8_value3 R4uObj_002553b8_value3;
typedef struct R4uObj_00255434_value2 R4uObj_00255434_value2;
typedef struct R4uObj_00255434_tmp R4uObj_00255434_tmp;
typedef struct R4uObj_00255434_object3 R4uObj_00255434_object3;
typedef struct R4uObj_002554a8_object R4uObj_002554a8_object;
typedef struct R4uObj_002558fc_value2 R4uObj_002558fc_value2;
typedef struct R4uObj_002558fc_tmp2 R4uObj_002558fc_tmp2;
typedef struct R4uObj_002558fc_object3 R4uObj_002558fc_object3;
typedef struct R4uObj_0025596c_object R4uObj_0025596c_object;
typedef struct R4uObj_00255d4c_value3 R4uObj_00255d4c_value3;
typedef struct R4uObj_00255d4c_tmp R4uObj_00255d4c_tmp;
typedef struct R4uObj_00255dc4_value2 R4uObj_00255dc4_value2;
typedef struct R4uObj_00255dc4_tmp R4uObj_00255dc4_tmp;
typedef struct R4uObj_00255dc4_object3 R4uObj_00255dc4_object3;
typedef struct R4uObj_00255e34_object R4uObj_00255e34_object;
typedef struct R4uObj_00256214_value3 R4uObj_00256214_value3;
typedef struct R4uObj_00256214_tmp R4uObj_00256214_tmp;
typedef struct R4uObj_0025628c_value2 R4uObj_0025628c_value2;
typedef struct R4uObj_0025628c_tmp R4uObj_0025628c_tmp;
typedef struct R4uObj_0025628c_object3 R4uObj_0025628c_object3;
typedef struct R4uObj_002562fc_object R4uObj_002562fc_object;
typedef struct R4uObj_002564c8_value R4uObj_002564c8_value;
typedef struct R4uObj_00256544_value R4uObj_00256544_value;
typedef struct R4uObj_00256544_ptr R4uObj_00256544_ptr;
typedef struct R4uObj_00256764_ptr R4uObj_00256764_ptr;
typedef struct R4uObj_00256828_value4 R4uObj_00256828_value4;
typedef struct R4uObj_00256828_ptr R4uObj_00256828_ptr;
typedef struct R4uObjNest_00256828_1 R4uObjNest_00256828_1;
typedef struct R4uObj_00256924_value R4uObj_00256924_value;
typedef struct R4uObj_00256a18_object R4uObj_00256a18_object;
typedef struct R4uObj_00256b64_object3 R4uObj_00256b64_object3;
typedef struct R4uObj_00256b64_value R4uObj_00256b64_value;
typedef struct R4uObj_00256b64_value2 R4uObj_00256b64_value2;
typedef struct R4uObj_00256b64_tmp2 R4uObj_00256b64_tmp2;
typedef struct R4uObj_00256b64_ptr R4uObj_00256b64_ptr;
typedef struct R4uObj_00257070_object3 R4uObj_00257070_object3;
typedef struct R4uObj_00257070_value R4uObj_00257070_value;
typedef struct R4uObj_00257070_object2 R4uObj_00257070_object2;
typedef struct R4uObj_00257070_ptr R4uObj_00257070_ptr;
typedef struct R4uObj_00257070_ptr2 R4uObj_00257070_ptr2;
typedef struct R4uObjNest_00257070_1 R4uObjNest_00257070_1;
typedef struct R4uObjNest_00257070_2 R4uObjNest_00257070_2;
typedef struct R4uObj_002572d0_value R4uObj_002572d0_value;
typedef struct R4uObj_002572d0_value2 R4uObj_002572d0_value2;
typedef struct R4uObj_002572d0_tmp2 R4uObj_002572d0_tmp2;
typedef struct R4uObj_002572d0_ptr R4uObj_002572d0_ptr;
typedef struct R4uObj_002573f0_value2 R4uObj_002573f0_value2;
typedef struct R4uObj_002573f0_value3 R4uObj_002573f0_value3;
typedef struct R4uObj_002573f0_tmp2 R4uObj_002573f0_tmp2;
typedef struct R4uObj_002573f0_ptr R4uObj_002573f0_ptr;
typedef struct R4uObj_002574d8_value R4uObj_002574d8_value;
typedef struct R4uObj_002574d8_value2 R4uObj_002574d8_value2;
typedef struct R4uObj_002574d8_tmp2 R4uObj_002574d8_tmp2;
typedef struct R4uObj_002574d8_ptr R4uObj_002574d8_ptr;
typedef struct R4uObj_002575c0_value2 R4uObj_002575c0_value2;
typedef struct R4uObj_002575c0_value3 R4uObj_002575c0_value3;
typedef struct R4uObj_002575c0_tmp2 R4uObj_002575c0_tmp2;
typedef struct R4uObj_002575c0_ptr R4uObj_002575c0_ptr;
typedef struct R4uObj_00257690_object R4uObj_00257690_object;
typedef struct R4uObj_0025770c_object R4uObj_0025770c_object;
typedef struct R4uObj_00257828_object R4uObj_00257828_object;
typedef struct R4uObj_00257860_object R4uObj_00257860_object;
typedef struct R4uObj_002578ec_object2 R4uObj_002578ec_object2;
typedef struct R4uObj_00257b5c_object R4uObj_00257b5c_object;
typedef struct R4uObj_00257b6c_object R4uObj_00257b6c_object;
typedef struct R4uObj_00257d90_ptr R4uObj_00257d90_ptr;
typedef struct R4uObj_00257d90_tmp4 R4uObj_00257d90_tmp4;
typedef struct R4uFrame_0024f134 R4uFrame_0024f134;
typedef struct R4uFrame_0024f1c0 R4uFrame_0024f1c0;
typedef struct R4uFrame_0024f3cc R4uFrame_0024f3cc;
typedef struct R4uFrame_0024f45c R4uFrame_0024f45c;
typedef struct R4uVt_0024f45c_ptr R4uVt_0024f45c_ptr;
typedef struct R4uFrame_0024f5a4 R4uFrame_0024f5a4;
typedef struct R4uFrame_0024f814 R4uFrame_0024f814;
typedef struct R4uVt_0024f814_ptr2 R4uVt_0024f814_ptr2;
typedef struct R4uFrame_0024f9ac R4uFrame_0024f9ac;
typedef struct R4uVt_0024f9ac_tmp R4uVt_0024f9ac_tmp;
typedef struct R4uVt_0024f9ac_ptr R4uVt_0024f9ac_ptr;
typedef struct R4uFrame_0024fc58 R4uFrame_0024fc58;
typedef struct R4uVt_0024fc58_obj1 R4uVt_0024fc58_obj1;
typedef struct R4uVt_0024fc58_ptr R4uVt_0024fc58_ptr;
typedef struct R4uFrame_0024fd4c R4uFrame_0024fd4c;
typedef struct R4uVt_0024fd4c_object R4uVt_0024fd4c_object;
typedef struct R4uFrame_0024feb0 R4uFrame_0024feb0;
typedef struct R4uVt_0024feb0_ptr R4uVt_0024feb0_ptr;
typedef struct R4uFrame_00250718 R4uFrame_00250718;
typedef struct R4uFrame_00250830 R4uFrame_00250830;
typedef struct R4uFrame_00250958 R4uFrame_00250958;
typedef struct R4uFrame_00250a58 R4uFrame_00250a58;
typedef struct R4uFrame_00250fa4 R4uFrame_00250fa4;
typedef struct R4uFrame_00251420 R4uFrame_00251420;
typedef struct R4uFrame_002515f0 R4uFrame_002515f0;
typedef struct R4uFrame_00251690 R4uFrame_00251690;
typedef struct R4uFrame_00251774 R4uFrame_00251774;
typedef struct R4uVt_00251774_object R4uVt_00251774_object;
typedef struct R4uFrame_00251984 R4uFrame_00251984;
typedef struct R4uFrame_00251ad0 R4uFrame_00251ad0;
typedef struct R4uVt_00251b48_object3 R4uVt_00251b48_object3;
typedef struct R4uFrame_00251bb8 R4uFrame_00251bb8;
typedef struct R4uVt_00251bb8_object R4uVt_00251bb8_object;
typedef struct R4uFrame_00251da0 R4uFrame_00251da0;
typedef struct R4uFrame_00251e94 R4uFrame_00251e94;
typedef struct R4uFrame_00251f30 R4uFrame_00251f30;
typedef struct R4uFrame_0025229c R4uFrame_0025229c;
typedef struct R4uVt_0025229c_ptr R4uVt_0025229c_ptr;
typedef struct R4uVt_002522f0_ptr R4uVt_002522f0_ptr;
typedef struct R4uVt_00252358_ptr R4uVt_00252358_ptr;
typedef struct R4uVt_002523e8_ptr R4uVt_002523e8_ptr;
typedef struct R4uVt_00252450_ptr R4uVt_00252450_ptr;
typedef struct R4uVt_002524c0_ptr R4uVt_002524c0_ptr;
typedef struct R4uVt_00252504_ptr R4uVt_00252504_ptr;
typedef struct R4uVt_0025257c_ptr R4uVt_0025257c_ptr;
typedef struct R4uVt_002525c0_ptr R4uVt_002525c0_ptr;
typedef struct R4uVt_00252630_ptr R4uVt_00252630_ptr;
typedef struct R4uVt_002526a8_ptr R4uVt_002526a8_ptr;
typedef struct R4uVt_0025270c_ptr R4uVt_0025270c_ptr;
typedef struct R4uVt_00252784_ptr R4uVt_00252784_ptr;
typedef struct R4uVt_00252824_ptr R4uVt_00252824_ptr;
typedef struct R4uVt_00252884_ptr R4uVt_00252884_ptr;
typedef struct R4uVt_002528ec_ptr R4uVt_002528ec_ptr;
typedef struct R4uVt_00252974_ptr R4uVt_00252974_ptr;
typedef struct R4uFrame_00252a24 R4uFrame_00252a24;
typedef struct R4uVt_00252a24_obj1 R4uVt_00252a24_obj1;
typedef struct R4uVt_00252a24_object2 R4uVt_00252a24_object2;
typedef struct R4uVt_00252bd4_object2 R4uVt_00252bd4_object2;
typedef struct R4uVt_00252bd4_ptr R4uVt_00252bd4_ptr;
typedef struct R4uVt_00252cd8_object R4uVt_00252cd8_object;
typedef struct R4uVt_00252cd8_ptr R4uVt_00252cd8_ptr;
typedef struct R4uFrame_00252ddc R4uFrame_00252ddc;
typedef struct R4uVt_00252ddc_ptr R4uVt_00252ddc_ptr;
typedef struct R4uFrame_00252e8c R4uFrame_00252e8c;
typedef struct R4uVt_00252e8c_ptr R4uVt_00252e8c_ptr;
typedef struct R4uFrame_00252f08 R4uFrame_00252f08;
typedef struct R4uVt_00252f08_ptr R4uVt_00252f08_ptr;
typedef struct R4uFrame_00252f80 R4uFrame_00252f80;
typedef struct R4uVt_00252f80_ptr2 R4uVt_00252f80_ptr2;
typedef struct R4uVt_00252f80_ptr R4uVt_00252f80_ptr;
typedef struct R4uFrame_00253034 R4uFrame_00253034;
typedef struct R4uVt_00253034_obj1 R4uVt_00253034_obj1;
typedef struct R4uVt_00253034_object R4uVt_00253034_object;
typedef struct R4uFrame_002530c0 R4uFrame_002530c0;
typedef struct R4uVt_002530c0_obj1 R4uVt_002530c0_obj1;
typedef struct R4uVt_002530c0_object R4uVt_002530c0_object;
typedef struct R4uFrame_0025314c R4uFrame_0025314c;
typedef struct R4uVt_0025314c_obj1 R4uVt_0025314c_obj1;
typedef struct R4uVt_0025314c_object R4uVt_0025314c_object;
typedef struct R4uFrame_002531d8 R4uFrame_002531d8;
typedef struct R4uVt_002531d8_obj1 R4uVt_002531d8_obj1;
typedef struct R4uVt_002531d8_object R4uVt_002531d8_object;
typedef struct R4uFrame_00253264 R4uFrame_00253264;
typedef struct R4uVt_00253264_obj1 R4uVt_00253264_obj1;
typedef struct R4uVt_00253264_object R4uVt_00253264_object;
typedef struct R4uFrame_00253304 R4uFrame_00253304;
typedef struct R4uVt_00253304_obj1 R4uVt_00253304_obj1;
typedef struct R4uVt_00253304_object R4uVt_00253304_object;
typedef struct R4uFrame_00253390 R4uFrame_00253390;
typedef struct R4uVt_00253390_obj1 R4uVt_00253390_obj1;
typedef struct R4uVt_00253390_object R4uVt_00253390_object;
typedef struct R4uFrame_0025341c R4uFrame_0025341c;
typedef struct R4uVt_0025341c_obj1 R4uVt_0025341c_obj1;
typedef struct R4uVt_0025341c_object R4uVt_0025341c_object;
typedef struct R4uFrame_002534a8 R4uFrame_002534a8;
typedef struct R4uVt_002534a8_obj1 R4uVt_002534a8_obj1;
typedef struct R4uVt_002534a8_object R4uVt_002534a8_object;
typedef struct R4uFrame_00253548 R4uFrame_00253548;
typedef struct R4uVt_00253548_obj1 R4uVt_00253548_obj1;
typedef struct R4uVt_00253548_object R4uVt_00253548_object;
typedef struct R4uFrame_002535dc R4uFrame_002535dc;
typedef struct R4uVt_002535dc_obj1 R4uVt_002535dc_obj1;
typedef struct R4uVt_002535dc_object R4uVt_002535dc_object;
typedef struct R4uFrame_0025367c R4uFrame_0025367c;
typedef struct R4uVt_0025367c_obj1 R4uVt_0025367c_obj1;
typedef struct R4uVt_0025367c_object2 R4uVt_0025367c_object2;
typedef struct R4uFrame_00253894 R4uFrame_00253894;
typedef struct R4uVt_00253894_ptr R4uVt_00253894_ptr;
typedef struct R4uFrame_00253930 R4uFrame_00253930;
typedef struct R4uVt_00253930_ptr R4uVt_00253930_ptr;
typedef struct R4uFrame_002539fc R4uFrame_002539fc;
typedef struct R4uFrame_00253ad4 R4uFrame_00253ad4;
typedef struct R4uFrame_00253b54 R4uFrame_00253b54;
typedef struct R4uFrame_00253bd4 R4uFrame_00253bd4;
typedef struct R4uVt_00253bd4_ptr R4uVt_00253bd4_ptr;
typedef struct R4uFrame_00253cb0 R4uFrame_00253cb0;
typedef struct R4uVt_00253cb0_ptr R4uVt_00253cb0_ptr;
typedef struct R4uFrame_00253d74 R4uFrame_00253d74;
typedef struct R4uFrame_00253e50 R4uFrame_00253e50;
typedef struct R4uVt_00253e50_obj1 R4uVt_00253e50_obj1;
typedef struct R4uVt_002540a4_object R4uVt_002540a4_object;
typedef struct R4uFrame_00254118 R4uFrame_00254118;
typedef struct R4uVt_00254118_object R4uVt_00254118_object;
typedef struct R4uFrame_00254394 R4uFrame_00254394;
typedef struct R4uVt_00254394_ptr R4uVt_00254394_ptr;
typedef struct R4uFrame_00254458 R4uFrame_00254458;
typedef struct R4uFrame_002544b8 R4uFrame_002544b8;
typedef struct R4uVt_00254518_ptr R4uVt_00254518_ptr;
typedef struct R4uVt_00254564_ptr R4uVt_00254564_ptr;
typedef struct R4uFrame_00254634 R4uFrame_00254634;
typedef struct R4uVt_00254634_ptr R4uVt_00254634_ptr;
typedef struct R4uVt_00254794_ptr R4uVt_00254794_ptr;
typedef struct R4uVt_00254928_ptr R4uVt_00254928_ptr;
typedef struct R4uFrame_002549d0 R4uFrame_002549d0;
typedef struct R4uFrame_00254bb8 R4uFrame_00254bb8;
typedef struct R4uFrame_00254c2c R4uFrame_00254c2c;
typedef struct R4uFrame_00254ce8 R4uFrame_00254ce8;
typedef struct R4uVt_00254ce8_object R4uVt_00254ce8_object;
typedef struct R4uFrame_00255014 R4uFrame_00255014;
typedef struct R4uFrame_0025526c R4uFrame_0025526c;
typedef struct R4uFrame_002553b8 R4uFrame_002553b8;
typedef struct R4uVt_00255434_object3 R4uVt_00255434_object3;
typedef struct R4uFrame_002554a8 R4uFrame_002554a8;
typedef struct R4uVt_002554a8_object R4uVt_002554a8_object;
typedef struct R4uVt_002558fc_object3 R4uVt_002558fc_object3;
typedef struct R4uFrame_0025596c R4uFrame_0025596c;
typedef struct R4uVt_0025596c_object R4uVt_0025596c_object;
typedef struct R4uFrame_00255d4c R4uFrame_00255d4c;
typedef struct R4uVt_00255dc4_object3 R4uVt_00255dc4_object3;
typedef struct R4uFrame_00255e34 R4uFrame_00255e34;
typedef struct R4uVt_00255e34_object R4uVt_00255e34_object;
typedef struct R4uFrame_00256214 R4uFrame_00256214;
typedef struct R4uVt_0025628c_object3 R4uVt_0025628c_object3;
typedef struct R4uFrame_002562fc R4uFrame_002562fc;
typedef struct R4uVt_002562fc_object R4uVt_002562fc_object;
typedef struct R4uVt_00256544_ptr R4uVt_00256544_ptr;
typedef struct R4uFrame_00256764 R4uFrame_00256764;
typedef struct R4uFrame_002567d4 R4uFrame_002567d4;
typedef struct R4uFrame_00256828 R4uFrame_00256828;
typedef struct R4uVt_00256828_ptr R4uVt_00256828_ptr;
typedef struct R4uFrame_00256924 R4uFrame_00256924;
typedef struct R4uFrame_00256a18 R4uFrame_00256a18;
typedef struct R4uVt_00256a18_object R4uVt_00256a18_object;
typedef struct R4uFrame_00256b64 R4uFrame_00256b64;
typedef struct R4uVt_00256b64_ptr R4uVt_00256b64_ptr;
typedef struct R4uFrame_00257070 R4uFrame_00257070;
typedef struct R4uVt_00257070_object2 R4uVt_00257070_object2;
typedef struct R4uVt_00257070_ptr R4uVt_00257070_ptr;
typedef struct R4uVt_00257070_ptr2 R4uVt_00257070_ptr2;
typedef struct R4uFrame_002572d0 R4uFrame_002572d0;
typedef struct R4uVt_002572d0_ptr R4uVt_002572d0_ptr;
typedef struct R4uFrame_002573f0 R4uFrame_002573f0;
typedef struct R4uVt_002573f0_ptr R4uVt_002573f0_ptr;
typedef struct R4uFrame_002574d8 R4uFrame_002574d8;
typedef struct R4uVt_002574d8_ptr R4uVt_002574d8_ptr;
typedef struct R4uFrame_002575c0 R4uFrame_002575c0;
typedef struct R4uVt_002575c0_ptr R4uVt_002575c0_ptr;
typedef struct R4uFrame_00257690 R4uFrame_00257690;
typedef struct R4uFrame_0025770c R4uFrame_0025770c;
typedef struct R4uFrame_00257788 R4uFrame_00257788;
typedef struct R4uFrame_002578ec R4uFrame_002578ec;
typedef struct R4uVt_002578ec_object2 R4uVt_002578ec_object2;
typedef struct R4uFrame_00257d90 R4uFrame_00257d90;

struct R4uFrame_0024f134 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0024f134, f_20) == 0x0, "R4uFrame_0024f134.f_20");

struct R4uFrame_0024f1c0 {
    u32 f_20;
    u8 f_1c[12];
};
_Static_assert(offsetof(R4uFrame_0024f1c0, f_20) == 0x0, "R4uFrame_0024f1c0.f_20");
_Static_assert(offsetof(R4uFrame_0024f1c0, f_1c) == 0x4, "R4uFrame_0024f1c0.f_1c");

struct R4uFrame_0024f3cc {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0024f3cc, f_30) == 0x0, "R4uFrame_0024f3cc.f_30");

struct R4uFrame_0024f45c {
    GT_PTR32(R4uObj_0024f45c_ptr) f_30[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024f45c, f_30) == 0x0, "R4uFrame_0024f45c.f_30");
#endif

typedef u32 (*R4uVfn_0024f45c_1)(void *);

struct R4uVt_0024f45c_ptr {
    u8 pad_0[292];
    GT_FNPTR32(R4uVfn_0024f45c_1) f_124;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024f45c_ptr, f_124) == 0x124, "R4uVt_0024f45c_ptr.f_124");
#endif

struct R4uFrame_0024f5a4 {
    u8 f_60[4];
    GT_PTR32(R4uObj_0024f5a4_ptr) f_5c;
    GT_PTR32(void) f_58;
    u32 f_54;
    u32 f_50;
    s32 f_4c;
    GT_PTR32(R4uObjNest_0024f5a4_1) f_48;
    u8 f_44[4];
    u8 f_40[16];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024f5a4, f_60) == 0x0, "R4uFrame_0024f5a4.f_60");
_Static_assert(offsetof(R4uFrame_0024f5a4, f_5c) == 0x4, "R4uFrame_0024f5a4.f_5c");
_Static_assert(offsetof(R4uFrame_0024f5a4, f_58) == 0x8, "R4uFrame_0024f5a4.f_58");
_Static_assert(offsetof(R4uFrame_0024f5a4, f_54) == 0xc, "R4uFrame_0024f5a4.f_54");
_Static_assert(offsetof(R4uFrame_0024f5a4, f_50) == 0x10, "R4uFrame_0024f5a4.f_50");
_Static_assert(offsetof(R4uFrame_0024f5a4, f_4c) == 0x14, "R4uFrame_0024f5a4.f_4c");
_Static_assert(offsetof(R4uFrame_0024f5a4, f_48) == 0x18, "R4uFrame_0024f5a4.f_48");
_Static_assert(offsetof(R4uFrame_0024f5a4, f_44) == 0x1c, "R4uFrame_0024f5a4.f_44");
_Static_assert(offsetof(R4uFrame_0024f5a4, f_40) == 0x20, "R4uFrame_0024f5a4.f_40");
#endif

struct R4uFrame_0024f814 {
    u8 f_40[4];
    s32 f_3c;
    u8 f_38[4];
    s32 f_34;
    u8 f_30[16];
};
_Static_assert(offsetof(R4uFrame_0024f814, f_40) == 0x0, "R4uFrame_0024f814.f_40");
_Static_assert(offsetof(R4uFrame_0024f814, f_3c) == 0x4, "R4uFrame_0024f814.f_3c");
_Static_assert(offsetof(R4uFrame_0024f814, f_38) == 0x8, "R4uFrame_0024f814.f_38");
_Static_assert(offsetof(R4uFrame_0024f814, f_34) == 0xc, "R4uFrame_0024f814.f_34");
_Static_assert(offsetof(R4uFrame_0024f814, f_30) == 0x10, "R4uFrame_0024f814.f_30");

typedef void (*R4uVfn_0024f814_1)(void *, void *);

typedef u32 (*R4uVfn_0024f814_2)(void *);

struct R4uVt_0024f814_ptr2 {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_0024f814_2) f_3c;
    u8 pad_40[28];
    GT_FNPTR32(R4uVfn_0024f814_1) f_5c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024f814_ptr2, f_3c) == 0x3c, "R4uVt_0024f814_ptr2.f_3c");
_Static_assert(offsetof(R4uVt_0024f814_ptr2, f_5c) == 0x5c, "R4uVt_0024f814_ptr2.f_5c");
#endif

struct R4uFrame_0024f9ac {
    u8 f_50;
    u8 f_4f[3];
    u8 f_4c[4];
    GT_PTR32(R4uObj_0024f9ac_ptr) f_48;
    GT_PTR32(R4uObj_0024f9ac_tmp) f_44;
    GT_PTR32(R4uObj_0024f9ac_tmp) f_40;
    GT_PTR32(void) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024f9ac, f_50) == 0x0, "R4uFrame_0024f9ac.f_50");
_Static_assert(offsetof(R4uFrame_0024f9ac, f_4f) == 0x1, "R4uFrame_0024f9ac.f_4f");
_Static_assert(offsetof(R4uFrame_0024f9ac, f_4c) == 0x4, "R4uFrame_0024f9ac.f_4c");
_Static_assert(offsetof(R4uFrame_0024f9ac, f_48) == 0x8, "R4uFrame_0024f9ac.f_48");
_Static_assert(offsetof(R4uFrame_0024f9ac, f_44) == 0xc, "R4uFrame_0024f9ac.f_44");
_Static_assert(offsetof(R4uFrame_0024f9ac, f_40) == 0x10, "R4uFrame_0024f9ac.f_40");
_Static_assert(offsetof(R4uFrame_0024f9ac, f_3c) == 0x14, "R4uFrame_0024f9ac.f_3c");
#endif

typedef u32 (*R4uVfn_0024f9ac_1)(void *, u32);

typedef u32 (*R4uVfn_0024f9ac_2)(void *);

typedef void * (*R4uVfn_0024f9ac_3)(void *);

struct R4uVt_0024f9ac_tmp {
    u8 pad_0[292];
    GT_FNPTR32(R4uVfn_0024f9ac_2) f_124;
    u8 pad_128[52];
    GT_FNPTR32(R4uVfn_0024f9ac_1) f_15c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024f9ac_tmp, f_124) == 0x124, "R4uVt_0024f9ac_tmp.f_124");
_Static_assert(offsetof(R4uVt_0024f9ac_tmp, f_15c) == 0x15c, "R4uVt_0024f9ac_tmp.f_15c");
#endif

struct R4uVt_0024f9ac_ptr {
    u8 pad_0[292];
    GT_FNPTR32(R4uVfn_0024f9ac_3) f_124;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024f9ac_ptr, f_124) == 0x124, "R4uVt_0024f9ac_ptr.f_124");
#endif

struct R4uFrame_0024fc58 {
    u8 f_30[4];
    GT_PTR32(u8) f_2c;
    GT_PTR32(R4uObj_0024fc58_obj1) f_28[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024fc58, f_30) == 0x0, "R4uFrame_0024fc58.f_30");
_Static_assert(offsetof(R4uFrame_0024fc58, f_2c) == 0x4, "R4uFrame_0024fc58.f_2c");
_Static_assert(offsetof(R4uFrame_0024fc58, f_28) == 0x8, "R4uFrame_0024fc58.f_28");
#endif

typedef void (*R4uFp_0024fc58_ptr2)(void *, void *);

typedef void (*R4uVfn_0024fc58_1)(void *, void *);

struct R4uVt_0024fc58_obj1 {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0024fc58_ptr2) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024fc58_obj1, f_108) == 0x108, "R4uVt_0024fc58_obj1.f_108");
#endif

struct R4uVt_0024fc58_ptr {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_0024fc58_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024fc58_ptr, f_c) == 0xc, "R4uVt_0024fc58_ptr.f_c");
#endif

struct R4uFrame_0024fd4c {
    u8 f_30;
    u8 f_2f[3];
    GT_PTR32(u8) f_2c;
    GT_PTR32(void) f_28;
    u32 f_24;
    GT_PTR32(void) f_20;
    u32 f_1c;
    u8 pad_end[8];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024fd4c, f_30) == 0x0, "R4uFrame_0024fd4c.f_30");
_Static_assert(offsetof(R4uFrame_0024fd4c, f_2f) == 0x1, "R4uFrame_0024fd4c.f_2f");
_Static_assert(offsetof(R4uFrame_0024fd4c, f_2c) == 0x4, "R4uFrame_0024fd4c.f_2c");
_Static_assert(offsetof(R4uFrame_0024fd4c, f_28) == 0x8, "R4uFrame_0024fd4c.f_28");
_Static_assert(offsetof(R4uFrame_0024fd4c, f_24) == 0xc, "R4uFrame_0024fd4c.f_24");
_Static_assert(offsetof(R4uFrame_0024fd4c, f_20) == 0x10, "R4uFrame_0024fd4c.f_20");
_Static_assert(offsetof(R4uFrame_0024fd4c, f_1c) == 0x14, "R4uFrame_0024fd4c.f_1c");
#endif

typedef void (*R4uFp_0024fd4c_ptr)(void *, void *);

struct R4uVt_0024fd4c_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0024fd4c_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024fd4c_object, f_108) == 0x108, "R4uVt_0024fd4c_object.f_108");
#endif

struct R4uFrame_0024feb0 {
    u8 f_50;
    u8 f_4f;
    u8 f_4e[2];
    GT_PTR32(R4uObj_0024feb0_tmp) f_4c;
    u8 f_48[4];
    GT_PTR32(R4uObj_0024feb0_ptr) f_44;
    GT_PTR32(R4uObj_0024feb0_tmp) f_40;
    GT_PTR32(R4uObj_0024feb0_tmp) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0024feb0, f_50) == 0x0, "R4uFrame_0024feb0.f_50");
_Static_assert(offsetof(R4uFrame_0024feb0, f_4f) == 0x1, "R4uFrame_0024feb0.f_4f");
_Static_assert(offsetof(R4uFrame_0024feb0, f_4e) == 0x2, "R4uFrame_0024feb0.f_4e");
_Static_assert(offsetof(R4uFrame_0024feb0, f_4c) == 0x4, "R4uFrame_0024feb0.f_4c");
_Static_assert(offsetof(R4uFrame_0024feb0, f_48) == 0x8, "R4uFrame_0024feb0.f_48");
_Static_assert(offsetof(R4uFrame_0024feb0, f_44) == 0xc, "R4uFrame_0024feb0.f_44");
_Static_assert(offsetof(R4uFrame_0024feb0, f_40) == 0x10, "R4uFrame_0024feb0.f_40");
_Static_assert(offsetof(R4uFrame_0024feb0, f_3c) == 0x14, "R4uFrame_0024feb0.f_3c");
#endif

typedef void (*R4uVfn_0024feb0_1)(void *, void *);

struct R4uVt_0024feb0_ptr {
    u8 pad_0[344];
    GT_FNPTR32(R4uVfn_0024feb0_1) f_158;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0024feb0_ptr, f_158) == 0x158, "R4uVt_0024feb0_ptr.f_158");
#endif

struct R4uFrame_00250718 {
    s32 f_40[4];
};
_Static_assert(offsetof(R4uFrame_00250718, f_40) == 0x0, "R4uFrame_00250718.f_40");

struct R4uFrame_00250830 {
    s32 f_30;
    u32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_00250830, f_30) == 0x0, "R4uFrame_00250830.f_30");
_Static_assert(offsetof(R4uFrame_00250830, f_2c) == 0x4, "R4uFrame_00250830.f_2c");

struct R4uFrame_00250958 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00250958, f_30) == 0x0, "R4uFrame_00250958.f_30");

struct R4uFrame_00250a58 {
    u32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00250a58, f_30) == 0x0, "R4uFrame_00250a58.f_30");

struct R4uFrame_00250fa4 {
    u8 f_30[4];
    GT_PTR32(void) f_2c;
    u8 f_28[4];
    u32 f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00250fa4, f_30) == 0x0, "R4uFrame_00250fa4.f_30");
_Static_assert(offsetof(R4uFrame_00250fa4, f_2c) == 0x4, "R4uFrame_00250fa4.f_2c");
_Static_assert(offsetof(R4uFrame_00250fa4, f_28) == 0x8, "R4uFrame_00250fa4.f_28");
_Static_assert(offsetof(R4uFrame_00250fa4, f_24) == 0xc, "R4uFrame_00250fa4.f_24");
#endif

struct R4uFrame_00251420 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00251420, f_20) == 0x0, "R4uFrame_00251420.f_20");

struct R4uFrame_002515f0 {
    u8 f_20[4];
    GT_PTR32(R4uObj_002515f0_ptr) f_1c;
    u32 f_18[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002515f0, f_20) == 0x0, "R4uFrame_002515f0.f_20");
_Static_assert(offsetof(R4uFrame_002515f0, f_1c) == 0x4, "R4uFrame_002515f0.f_1c");
_Static_assert(offsetof(R4uFrame_002515f0, f_18) == 0x8, "R4uFrame_002515f0.f_18");
#endif

struct R4uFrame_00251690 {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c;
    u8 f_18[8];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00251690, f_20) == 0x0, "R4uFrame_00251690.f_20");
_Static_assert(offsetof(R4uFrame_00251690, f_1f) == 0x1, "R4uFrame_00251690.f_1f");
_Static_assert(offsetof(R4uFrame_00251690, f_1c) == 0x4, "R4uFrame_00251690.f_1c");
_Static_assert(offsetof(R4uFrame_00251690, f_18) == 0x8, "R4uFrame_00251690.f_18");
#endif

struct R4uFrame_00251774 {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00251774, f_20) == 0x0, "R4uFrame_00251774.f_20");
_Static_assert(offsetof(R4uFrame_00251774, f_1f) == 0x1, "R4uFrame_00251774.f_1f");
_Static_assert(offsetof(R4uFrame_00251774, f_1c) == 0x4, "R4uFrame_00251774.f_1c");
#endif

typedef void (*R4uFp_00251774_ptr)(void *, void *);

struct R4uVt_00251774_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_00251774_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00251774_object, f_108) == 0x108, "R4uVt_00251774_object.f_108");
#endif

struct R4uFrame_00251984 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_00251984, f_30) == 0x0, "R4uFrame_00251984.f_30");

struct R4uFrame_00251ad0 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00251ad0, f_20) == 0x0, "R4uFrame_00251ad0.f_20");

typedef u16 (*R4uVfn_00251b48_1)(void *);

struct R4uVt_00251b48_object3 {
    u8 pad_0[56];
    GT_FNPTR32(R4uVfn_00251b48_1) f_38;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00251b48_object3, f_38) == 0x38, "R4uVt_00251b48_object3.f_38");
#endif

struct R4uFrame_00251bb8 {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00251bb8, f_20) == 0x0, "R4uFrame_00251bb8.f_20");
_Static_assert(offsetof(R4uFrame_00251bb8, f_1f) == 0x1, "R4uFrame_00251bb8.f_1f");
_Static_assert(offsetof(R4uFrame_00251bb8, f_1c) == 0x4, "R4uFrame_00251bb8.f_1c");
#endif

typedef void (*R4uFp_00251bb8_ptr)(void *, void *);

struct R4uVt_00251bb8_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_00251bb8_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00251bb8_object, f_108) == 0x108, "R4uVt_00251bb8_object.f_108");
#endif

struct R4uFrame_00251da0 {
    s32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_00251da0, f_20) == 0x0, "R4uFrame_00251da0.f_20");

struct R4uFrame_00251e94 {
    s32 f_30;
    u32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_00251e94, f_30) == 0x0, "R4uFrame_00251e94.f_30");
_Static_assert(offsetof(R4uFrame_00251e94, f_2c) == 0x4, "R4uFrame_00251e94.f_2c");

struct R4uFrame_00251f30 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_00251f30, f_20) == 0x0, "R4uFrame_00251f30.f_20");

struct R4uFrame_0025229c {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_0025229c, f_20) == 0x0, "R4uFrame_0025229c.f_20");

typedef void (*R4uVfn_0025229c_1)(void *, void *);

struct R4uVt_0025229c_ptr {
    u8 pad_0[344];
    GT_FNPTR32(R4uVfn_0025229c_1) f_158;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025229c_ptr, f_158) == 0x158, "R4uVt_0025229c_ptr.f_158");
#endif

typedef void (*R4uVfn_002522f0_1)(u32, void *, void *);

struct R4uVt_002522f0_ptr {
    u8 pad_0[296];
    GT_FNPTR32(R4uVfn_002522f0_1) f_128;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002522f0_ptr, f_128) == 0x128, "R4uVt_002522f0_ptr.f_128");
#endif

typedef s32 (*R4uVfn_00252358_1)(void *);

struct R4uVt_00252358_ptr {
    u8 pad_0[352];
    GT_FNPTR32(R4uVfn_00252358_1) f_160;
    GT_FNPTR32(R4uVfn_00252358_1) f_164;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252358_ptr, f_160) == 0x160, "R4uVt_00252358_ptr.f_160");
_Static_assert(offsetof(R4uVt_00252358_ptr, f_164) == 0x164, "R4uVt_00252358_ptr.f_164");
#endif

typedef void (*R4uVfn_002523e8_1)(u32, void *, void *);

struct R4uVt_002523e8_ptr {
    u8 pad_0[332];
    GT_FNPTR32(R4uVfn_002523e8_1) f_14c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002523e8_ptr, f_14c) == 0x14c, "R4uVt_002523e8_ptr.f_14c");
#endif

typedef u32 (*R4uVfn_00252450_1)(void *, void *);

struct R4uVt_00252450_ptr {
    u8 pad_0[364];
    GT_FNPTR32(R4uVfn_00252450_1) f_16c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252450_ptr, f_16c) == 0x16c, "R4uVt_00252450_ptr.f_16c");
#endif

typedef u32 (*R4uVfn_002524c0_1)(void *);

struct R4uVt_002524c0_ptr {
    u8 pad_0[360];
    GT_FNPTR32(R4uVfn_002524c0_1) f_168;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002524c0_ptr, f_168) == 0x168, "R4uVt_002524c0_ptr.f_168");
#endif

typedef void (*R4uVfn_00252504_1)(u32, void *, void *, u32);

struct R4uVt_00252504_ptr {
    u8 pad_0[312];
    GT_FNPTR32(R4uVfn_00252504_1) f_138;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252504_ptr, f_138) == 0x138, "R4uVt_00252504_ptr.f_138");
#endif

typedef u32 (*R4uVfn_0025257c_1)(void *);

struct R4uVt_0025257c_ptr {
    u8 pad_0[360];
    GT_FNPTR32(R4uVfn_0025257c_1) f_168;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025257c_ptr, f_168) == 0x168, "R4uVt_0025257c_ptr.f_168");
#endif

typedef void (*R4uVfn_002525c0_1)(void *, void *, u32, u32);

struct R4uVt_002525c0_ptr {
    u8 pad_0[324];
    GT_FNPTR32(R4uVfn_002525c0_1) f_144;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002525c0_ptr, f_144) == 0x144, "R4uVt_002525c0_ptr.f_144");
#endif

typedef void (*R4uVfn_00252630_1)(u32, void *, void *, u32);

struct R4uVt_00252630_ptr {
    u8 pad_0[320];
    GT_FNPTR32(R4uVfn_00252630_1) f_140;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252630_ptr, f_140) == 0x140, "R4uVt_00252630_ptr.f_140");
#endif

typedef u32 (*R4uVfn_002526a8_1)(void *, void *, u32);

struct R4uVt_002526a8_ptr {
    u8 pad_0[316];
    GT_FNPTR32(R4uVfn_002526a8_1) f_13c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002526a8_ptr, f_13c) == 0x13c, "R4uVt_002526a8_ptr.f_13c");
#endif

typedef u32 (*R4uVfn_0025270c_1)(void *, void *, u32, u32);

struct R4uVt_0025270c_ptr {
    u8 pad_0[308];
    GT_FNPTR32(R4uVfn_0025270c_1) f_134;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025270c_ptr, f_134) == 0x134, "R4uVt_0025270c_ptr.f_134");
#endif

typedef void (*R4uVfn_00252784_1)(u32, void *, void *, u32);

struct R4uVt_00252784_ptr {
    u8 pad_0[304];
    GT_FNPTR32(R4uVfn_00252784_1) f_130;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252784_ptr, f_130) == 0x130, "R4uVt_00252784_ptr.f_130");
#endif

typedef void (*R4uVfn_00252824_1)(void *, void *, u32);

struct R4uVt_00252824_ptr {
    u8 pad_0[300];
    GT_FNPTR32(R4uVfn_00252824_1) f_12c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252824_ptr, f_12c) == 0x12c, "R4uVt_00252824_ptr.f_12c");
#endif

typedef void (*R4uVfn_00252884_1)(u32, void *, void *);

struct R4uVt_00252884_ptr {
    u8 pad_0[296];
    GT_FNPTR32(R4uVfn_00252884_1) f_128;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252884_ptr, f_128) == 0x128, "R4uVt_00252884_ptr.f_128");
#endif

typedef void (*R4uVfn_002528ec_1)(void *, void *, u32);

struct R4uVt_002528ec_ptr {
    u8 pad_0[268];
    GT_FNPTR32(R4uVfn_002528ec_1) f_10c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002528ec_ptr, f_10c) == 0x10c, "R4uVt_002528ec_ptr.f_10c");
#endif

typedef void (*R4uVfn_00252974_1)(void *, void *);

struct R4uVt_00252974_ptr {
    u8 pad_0[340];
    GT_FNPTR32(R4uVfn_00252974_1) f_154;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252974_ptr, f_154) == 0x154, "R4uVt_00252974_ptr.f_154");
#endif

struct R4uFrame_00252a24 {
    GT_PTR32(R4uObj_00252a24_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00252a24, f_20) == 0x0, "R4uFrame_00252a24.f_20");
#endif

typedef void (*R4uVfn_00252a24_1)(u32, void *);

typedef s32 (*R4uVfn_00252a24_2)(void *, void *, void *, void *);

struct R4uVt_00252a24_obj1 {
    u8 pad_0[92];
    GT_FNPTR32(R4uVfn_00252a24_1) f_5c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252a24_obj1, f_5c) == 0x5c, "R4uVt_00252a24_obj1.f_5c");
#endif

struct R4uVt_00252a24_object2 {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_00252a24_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252a24_object2, f_28) == 0x28, "R4uVt_00252a24_object2.f_28");
#endif

typedef void (*R4uFp_00252bd4_ptr2)(u32, void *, u32);

typedef void (*R4uVfn_00252bd4_1)(u32, void *, void *);

typedef s32 (*R4uVfn_00252bd4_2)(void *);

typedef u32 (*R4uVfn_00252bd4_3)(void *);

struct R4uVt_00252bd4_object2 {
    u8 pad_0[132];
    GT_FNPTR32(R4uFp_00252bd4_ptr2) f_84;
    u8 pad_88[20];
    GT_FNPTR32(R4uVfn_00252bd4_1) f_9c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252bd4_object2, f_84) == 0x84, "R4uVt_00252bd4_object2.f_84");
_Static_assert(offsetof(R4uVt_00252bd4_object2, f_9c) == 0x9c, "R4uVt_00252bd4_object2.f_9c");
#endif

struct R4uVt_00252bd4_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_00252bd4_3) f_4c;
    u8 pad_50[272];
    GT_FNPTR32(R4uVfn_00252bd4_2) f_160;
    GT_FNPTR32(R4uVfn_00252bd4_2) f_164;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252bd4_ptr, f_4c) == 0x4c, "R4uVt_00252bd4_ptr.f_4c");
_Static_assert(offsetof(R4uVt_00252bd4_ptr, f_160) == 0x160, "R4uVt_00252bd4_ptr.f_160");
_Static_assert(offsetof(R4uVt_00252bd4_ptr, f_164) == 0x164, "R4uVt_00252bd4_ptr.f_164");
#endif

typedef void (*R4uFp_00252cd8_ptr2)(void *, void *, u32);

typedef s32 (*R4uVfn_00252cd8_1)(void *);

typedef void * (*R4uVfn_00252cd8_2)(void *);

struct R4uVt_00252cd8_object {
    u8 pad_0[136];
    GT_FNPTR32(R4uFp_00252cd8_ptr2) f_88;
    u8 pad_8c[20];
    GT_FNPTR32(R4uFp_00252cd8_ptr2) f_a0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252cd8_object, f_88) == 0x88, "R4uVt_00252cd8_object.f_88");
_Static_assert(offsetof(R4uVt_00252cd8_object, f_a0) == 0xa0, "R4uVt_00252cd8_object.f_a0");
#endif

struct R4uVt_00252cd8_ptr {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_00252cd8_2) f_4c;
    u8 pad_50[272];
    GT_FNPTR32(R4uVfn_00252cd8_1) f_160;
    GT_FNPTR32(R4uVfn_00252cd8_1) f_164;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252cd8_ptr, f_4c) == 0x4c, "R4uVt_00252cd8_ptr.f_4c");
_Static_assert(offsetof(R4uVt_00252cd8_ptr, f_160) == 0x160, "R4uVt_00252cd8_ptr.f_160");
_Static_assert(offsetof(R4uVt_00252cd8_ptr, f_164) == 0x164, "R4uVt_00252cd8_ptr.f_164");
#endif

struct R4uFrame_00252ddc {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00252ddc, f_20) == 0x0, "R4uFrame_00252ddc.f_20");

typedef s32 (*R4uVfn_00252ddc_1)(void *);

typedef void (*R4uVfn_00252ddc_2)(void *, void *);

struct R4uVt_00252ddc_ptr {
    u8 pad_0[92];
    GT_FNPTR32(R4uVfn_00252ddc_2) f_5c;
    u8 pad_60[260];
    GT_FNPTR32(R4uVfn_00252ddc_1) f_164;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252ddc_ptr, f_5c) == 0x5c, "R4uVt_00252ddc_ptr.f_5c");
_Static_assert(offsetof(R4uVt_00252ddc_ptr, f_164) == 0x164, "R4uVt_00252ddc_ptr.f_164");
#endif

struct R4uFrame_00252e8c {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00252e8c, f_20) == 0x0, "R4uFrame_00252e8c.f_20");

typedef void (*R4uVfn_00252e8c_1)(void *, void *);

struct R4uVt_00252e8c_ptr {
    u8 pad_0[92];
    GT_FNPTR32(R4uVfn_00252e8c_1) f_5c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252e8c_ptr, f_5c) == 0x5c, "R4uVt_00252e8c_ptr.f_5c");
#endif

struct R4uFrame_00252f08 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00252f08, f_20) == 0x0, "R4uFrame_00252f08.f_20");

typedef void (*R4uVfn_00252f08_1)(void *, void *);

struct R4uVt_00252f08_ptr {
    u8 pad_0[92];
    GT_FNPTR32(R4uVfn_00252f08_1) f_5c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252f08_ptr, f_5c) == 0x5c, "R4uVt_00252f08_ptr.f_5c");
#endif

struct R4uFrame_00252f80 {
    u8 f_30[16];
};
_Static_assert(offsetof(R4uFrame_00252f80, f_30) == 0x0, "R4uFrame_00252f80.f_30");

typedef void (*R4uFp_00252f80_ptr3)(u32, void *, void *, void *);

typedef void (*R4uVfn_00252f80_1)(void *, void *);

struct R4uVt_00252f80_ptr2 {
    u8 pad_0[328];
    GT_FNPTR32(R4uFp_00252f80_ptr3) f_148;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252f80_ptr2, f_148) == 0x148, "R4uVt_00252f80_ptr2.f_148");
#endif

struct R4uVt_00252f80_ptr {
    u8 pad_0[92];
    GT_FNPTR32(R4uVfn_00252f80_1) f_5c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00252f80_ptr, f_5c) == 0x5c, "R4uVt_00252f80_ptr.f_5c");
#endif

struct R4uFrame_00253034 {
    GT_PTR32(R4uObj_00253034_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00253034, f_20) == 0x0, "R4uFrame_00253034.f_20");
#endif

typedef u32 (*R4uVfn_00253034_1)(void *);

typedef s32 (*R4uVfn_00253034_2)(void *, void *, void *, void *, void *, void *, float, float);

struct R4uVt_00253034_obj1 {
    u8 pad_0[48];
    GT_FNPTR32(R4uVfn_00253034_1) f_30;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253034_obj1, f_30) == 0x30, "R4uVt_00253034_obj1.f_30");
#endif

struct R4uVt_00253034_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_00253034_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253034_object, f_28) == 0x28, "R4uVt_00253034_object.f_28");
#endif

struct R4uFrame_002530c0 {
    GT_PTR32(R4uObj_002530c0_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002530c0, f_20) == 0x0, "R4uFrame_002530c0.f_20");
#endif

typedef u32 (*R4uVfn_002530c0_1)(void *);

typedef s32 (*R4uVfn_002530c0_2)(void *, void *, void *, void *, void *, float, float);

struct R4uVt_002530c0_obj1 {
    u8 pad_0[52];
    GT_FNPTR32(R4uVfn_002530c0_1) f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002530c0_obj1, f_34) == 0x34, "R4uVt_002530c0_obj1.f_34");
#endif

struct R4uVt_002530c0_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_002530c0_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002530c0_object, f_28) == 0x28, "R4uVt_002530c0_object.f_28");
#endif

struct R4uFrame_0025314c {
    GT_PTR32(R4uObj_0025314c_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025314c, f_20) == 0x0, "R4uFrame_0025314c.f_20");
#endif

typedef u32 (*R4uVfn_0025314c_1)(void *);

typedef s32 (*R4uVfn_0025314c_2)(void *, void *, void *, void *, void *, float, float);

struct R4uVt_0025314c_obj1 {
    u8 pad_0[56];
    GT_FNPTR32(R4uVfn_0025314c_1) f_38;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025314c_obj1, f_38) == 0x38, "R4uVt_0025314c_obj1.f_38");
#endif

struct R4uVt_0025314c_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_0025314c_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025314c_object, f_28) == 0x28, "R4uVt_0025314c_object.f_28");
#endif

struct R4uFrame_002531d8 {
    GT_PTR32(R4uObj_002531d8_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002531d8, f_20) == 0x0, "R4uFrame_002531d8.f_20");
#endif

typedef u32 (*R4uVfn_002531d8_1)(void *);

typedef s32 (*R4uVfn_002531d8_2)(void *, void *, void *, void *, float);

struct R4uVt_002531d8_obj1 {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_002531d8_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002531d8_obj1, f_3c) == 0x3c, "R4uVt_002531d8_obj1.f_3c");
#endif

struct R4uVt_002531d8_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_002531d8_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002531d8_object, f_28) == 0x28, "R4uVt_002531d8_object.f_28");
#endif

struct R4uFrame_00253264 {
    GT_PTR32(R4uObj_00253264_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00253264, f_20) == 0x0, "R4uFrame_00253264.f_20");
#endif

typedef u64 (*R4uVfn_00253264_1)(void *);

typedef s32 (*R4uVfn_00253264_2)(void *, void *, void *, void *, void *);

struct R4uVt_00253264_obj1 {
    u8 pad_0[64];
    GT_FNPTR32(R4uVfn_00253264_1) f_40;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253264_obj1, f_40) == 0x40, "R4uVt_00253264_obj1.f_40");
#endif

struct R4uVt_00253264_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_00253264_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253264_object, f_28) == 0x28, "R4uVt_00253264_object.f_28");
#endif

struct R4uFrame_00253304 {
    GT_PTR32(R4uObj_00253304_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00253304, f_20) == 0x0, "R4uFrame_00253304.f_20");
#endif

typedef u32 (*R4uVfn_00253304_1)(void *);

typedef s32 (*R4uVfn_00253304_2)(void *, void *, void *, void *, void *, float);

struct R4uVt_00253304_obj1 {
    u8 pad_0[68];
    GT_FNPTR32(R4uVfn_00253304_1) f_44;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253304_obj1, f_44) == 0x44, "R4uVt_00253304_obj1.f_44");
#endif

struct R4uVt_00253304_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_00253304_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253304_object, f_28) == 0x28, "R4uVt_00253304_object.f_28");
#endif

struct R4uFrame_00253390 {
    GT_PTR32(R4uObj_00253390_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00253390, f_20) == 0x0, "R4uFrame_00253390.f_20");
#endif

typedef u32 (*R4uVfn_00253390_1)(void *);

typedef s32 (*R4uVfn_00253390_2)(void *, void *, void *, void *, void *, float);

struct R4uVt_00253390_obj1 {
    u8 pad_0[72];
    GT_FNPTR32(R4uVfn_00253390_1) f_48;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253390_obj1, f_48) == 0x48, "R4uVt_00253390_obj1.f_48");
#endif

struct R4uVt_00253390_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_00253390_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253390_object, f_28) == 0x28, "R4uVt_00253390_object.f_28");
#endif

struct R4uFrame_0025341c {
    GT_PTR32(R4uObj_0025341c_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025341c, f_20) == 0x0, "R4uFrame_0025341c.f_20");
#endif

typedef u32 (*R4uVfn_0025341c_1)(void *);

typedef s32 (*R4uVfn_0025341c_2)(void *, void *, void *, float);

struct R4uVt_0025341c_obj1 {
    u8 pad_0[76];
    GT_FNPTR32(R4uVfn_0025341c_1) f_4c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025341c_obj1, f_4c) == 0x4c, "R4uVt_0025341c_obj1.f_4c");
#endif

struct R4uVt_0025341c_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_0025341c_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025341c_object, f_28) == 0x28, "R4uVt_0025341c_object.f_28");
#endif

struct R4uFrame_002534a8 {
    GT_PTR32(R4uObj_002534a8_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002534a8, f_20) == 0x0, "R4uFrame_002534a8.f_20");
#endif

typedef u64 (*R4uVfn_002534a8_1)(void *);

typedef s32 (*R4uVfn_002534a8_2)(void *, void *, void *, void *);

struct R4uVt_002534a8_obj1 {
    u8 pad_0[80];
    GT_FNPTR32(R4uVfn_002534a8_1) f_50;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002534a8_obj1, f_50) == 0x50, "R4uVt_002534a8_obj1.f_50");
#endif

struct R4uVt_002534a8_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_002534a8_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002534a8_object, f_28) == 0x28, "R4uVt_002534a8_object.f_28");
#endif

struct R4uFrame_00253548 {
    GT_PTR32(R4uObj_00253548_obj1) f_30[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00253548, f_30) == 0x0, "R4uFrame_00253548.f_30");
#endif

typedef float (*R4uVfn_00253548_1)(void *);

typedef s32 (*R4uVfn_00253548_2)(void *, void *, void *, void *);

struct R4uVt_00253548_obj1 {
    u8 pad_0[84];
    GT_FNPTR32(R4uVfn_00253548_1) f_54;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253548_obj1, f_54) == 0x54, "R4uVt_00253548_obj1.f_54");
#endif

struct R4uVt_00253548_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_00253548_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253548_object, f_28) == 0x28, "R4uVt_00253548_object.f_28");
#endif

struct R4uFrame_002535dc {
    GT_PTR32(R4uObj_002535dc_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002535dc, f_20) == 0x0, "R4uFrame_002535dc.f_20");
#endif

typedef u64 (*R4uVfn_002535dc_1)(void *);

typedef s32 (*R4uVfn_002535dc_2)(void *, void *, void *, void *);

struct R4uVt_002535dc_obj1 {
    u8 pad_0[88];
    GT_FNPTR32(R4uVfn_002535dc_1) f_58;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002535dc_obj1, f_58) == 0x58, "R4uVt_002535dc_obj1.f_58");
#endif

struct R4uVt_002535dc_object {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_002535dc_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002535dc_object, f_28) == 0x28, "R4uVt_002535dc_object.f_28");
#endif

struct R4uFrame_0025367c {
    GT_PTR32(R4uObj_0025367c_obj1) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025367c, f_20) == 0x0, "R4uFrame_0025367c.f_20");
#endif

typedef void (*R4uVfn_0025367c_1)(u32, void *);

typedef s32 (*R4uVfn_0025367c_2)(void *, void *, void *, void *, void *, float, float, float);

struct R4uVt_0025367c_obj1 {
    u8 pad_0[12];
    GT_FNPTR32(R4uVfn_0025367c_1) f_c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025367c_obj1, f_c) == 0xc, "R4uVt_0025367c_obj1.f_c");
#endif

struct R4uVt_0025367c_object2 {
    u8 pad_0[40];
    GT_FNPTR32(R4uVfn_0025367c_2) f_28;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025367c_object2, f_28) == 0x28, "R4uVt_0025367c_object2.f_28");
#endif

struct R4uFrame_00253894 {
    s32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_00253894, f_20) == 0x0, "R4uFrame_00253894.f_20");

typedef u32 (*R4uVfn_00253894_1)(void *);

struct R4uVt_00253894_ptr {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_00253894_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253894_ptr, f_3c) == 0x3c, "R4uVt_00253894_ptr.f_3c");
#endif

struct R4uFrame_00253930 {
    u8 f_30[4];
    s32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_00253930, f_30) == 0x0, "R4uFrame_00253930.f_30");
_Static_assert(offsetof(R4uFrame_00253930, f_2c) == 0x4, "R4uFrame_00253930.f_2c");

typedef void (*R4uVfn_00253930_1)(void *, void *);

struct R4uVt_00253930_ptr {
    u8 pad_0[92];
    GT_FNPTR32(R4uVfn_00253930_1) f_5c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253930_ptr, f_5c) == 0x5c, "R4uVt_00253930_ptr.f_5c");
#endif

struct R4uFrame_002539fc {
    u32 f_30;
    u32 f_2c;
    u8 f_28[8];
};
_Static_assert(offsetof(R4uFrame_002539fc, f_30) == 0x0, "R4uFrame_002539fc.f_30");
_Static_assert(offsetof(R4uFrame_002539fc, f_2c) == 0x4, "R4uFrame_002539fc.f_2c");
_Static_assert(offsetof(R4uFrame_002539fc, f_28) == 0x8, "R4uFrame_002539fc.f_28");

struct R4uFrame_00253ad4 {
    GT_PTR32(void) f_30[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00253ad4, f_30) == 0x0, "R4uFrame_00253ad4.f_30");
#endif

struct R4uFrame_00253b54 {
    GT_PTR32(void) f_30[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00253b54, f_30) == 0x0, "R4uFrame_00253b54.f_30");
#endif

struct R4uFrame_00253bd4 {
    u8 f_30[4];
    s32 f_2c;
    u32 f_28[2];
};
_Static_assert(offsetof(R4uFrame_00253bd4, f_30) == 0x0, "R4uFrame_00253bd4.f_30");
_Static_assert(offsetof(R4uFrame_00253bd4, f_2c) == 0x4, "R4uFrame_00253bd4.f_2c");
_Static_assert(offsetof(R4uFrame_00253bd4, f_28) == 0x8, "R4uFrame_00253bd4.f_28");

typedef void (*R4uVfn_00253bd4_1)(void *, void *);

struct R4uVt_00253bd4_ptr {
    u8 pad_0[92];
    GT_FNPTR32(R4uVfn_00253bd4_1) f_5c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253bd4_ptr, f_5c) == 0x5c, "R4uVt_00253bd4_ptr.f_5c");
#endif

struct R4uFrame_00253cb0 {
    s32 f_30;
    u32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_00253cb0, f_30) == 0x0, "R4uFrame_00253cb0.f_30");
_Static_assert(offsetof(R4uFrame_00253cb0, f_2c) == 0x4, "R4uFrame_00253cb0.f_2c");

typedef u32 (*R4uVfn_00253cb0_1)(void *);

struct R4uVt_00253cb0_ptr {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_00253cb0_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253cb0_ptr, f_3c) == 0x3c, "R4uVt_00253cb0_ptr.f_3c");
#endif

struct R4uFrame_00253d74 {
    s32 f_30;
    s32 f_2c;
    u32 f_28[2];
};
_Static_assert(offsetof(R4uFrame_00253d74, f_30) == 0x0, "R4uFrame_00253d74.f_30");
_Static_assert(offsetof(R4uFrame_00253d74, f_2c) == 0x4, "R4uFrame_00253d74.f_2c");
_Static_assert(offsetof(R4uFrame_00253d74, f_28) == 0x8, "R4uFrame_00253d74.f_28");

struct R4uFrame_00253e50 {
    GT_PTR32(R4uObj_00253e50_obj1) f_20;
    u32 f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00253e50, f_20) == 0x0, "R4uFrame_00253e50.f_20");
_Static_assert(offsetof(R4uFrame_00253e50, f_1c) == 0x4, "R4uFrame_00253e50.f_1c");
#endif

typedef u32 (*R4uVfn_00253e50_1)(void *);

struct R4uVt_00253e50_obj1 {
    u8 pad_0[124];
    GT_FNPTR32(R4uVfn_00253e50_1) f_7c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00253e50_obj1, f_7c) == 0x7c, "R4uVt_00253e50_obj1.f_7c");
#endif

typedef u32 (*R4uVfn_002540a4_1)(void *);

struct R4uVt_002540a4_object {
    u8 pad_0[216];
    GT_FNPTR32(R4uVfn_002540a4_1) f_d8;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002540a4_object, f_d8) == 0xd8, "R4uVt_002540a4_object.f_d8");
#endif

struct R4uFrame_00254118 {
    u8 f_30;
    u8 f_2f[3];
    GT_PTR32(u8) f_2c;
    GT_PTR32(void) f_28;
    u32 f_24;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00254118, f_30) == 0x0, "R4uFrame_00254118.f_30");
_Static_assert(offsetof(R4uFrame_00254118, f_2f) == 0x1, "R4uFrame_00254118.f_2f");
_Static_assert(offsetof(R4uFrame_00254118, f_2c) == 0x4, "R4uFrame_00254118.f_2c");
_Static_assert(offsetof(R4uFrame_00254118, f_28) == 0x8, "R4uFrame_00254118.f_28");
_Static_assert(offsetof(R4uFrame_00254118, f_24) == 0xc, "R4uFrame_00254118.f_24");
#endif

typedef void (*R4uFp_00254118_ptr)(void *, void *);

struct R4uVt_00254118_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_00254118_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00254118_object, f_108) == 0x108, "R4uVt_00254118_object.f_108");
#endif

struct R4uFrame_00254394 {
    GT_PTR32(void) f_30[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00254394, f_30) == 0x0, "R4uFrame_00254394.f_30");
#endif

typedef u32 (*R4uVfn_00254394_1)(void *);

struct R4uVt_00254394_ptr {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_00254394_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00254394_ptr, f_120) == 0x120, "R4uVt_00254394_ptr.f_120");
#endif

struct R4uFrame_00254458 {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00254458, f_20) == 0x0, "R4uFrame_00254458.f_20");
#endif

struct R4uFrame_002544b8 {
    GT_PTR32(void) f_20[4];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002544b8, f_20) == 0x0, "R4uFrame_002544b8.f_20");
#endif

typedef s32 (*R4uVfn_00254518_1)(void *);

struct R4uVt_00254518_ptr {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_00254518_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00254518_ptr, f_120) == 0x120, "R4uVt_00254518_ptr.f_120");
#endif

typedef u32 (*R4uVfn_00254564_1)(void *);

struct R4uVt_00254564_ptr {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_00254564_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00254564_ptr, f_120) == 0x120, "R4uVt_00254564_ptr.f_120");
#endif

struct R4uFrame_00254634 {
    GT_PTR32(void) f_30;
    u32 f_2c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00254634, f_30) == 0x0, "R4uFrame_00254634.f_30");
_Static_assert(offsetof(R4uFrame_00254634, f_2c) == 0x4, "R4uFrame_00254634.f_2c");
#endif

typedef u32 (*R4uVfn_00254634_1)(void *);

struct R4uVt_00254634_ptr {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_00254634_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00254634_ptr, f_120) == 0x120, "R4uVt_00254634_ptr.f_120");
#endif

typedef u32 (*R4uVfn_00254794_1)(void *);

struct R4uVt_00254794_ptr {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_00254794_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00254794_ptr, f_120) == 0x120, "R4uVt_00254794_ptr.f_120");
#endif

typedef void (*R4uVfn_00254928_1)(void *, void *);

struct R4uVt_00254928_ptr {
    u8 pad_0[4];
    GT_FNPTR32(R4uVfn_00254928_1) f_4;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00254928_ptr, f_4) == 0x4, "R4uVt_00254928_ptr.f_4");
#endif

struct R4uFrame_002549d0 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_002549d0, f_20) == 0x0, "R4uFrame_002549d0.f_20");

struct R4uFrame_00254bb8 {
    s32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_00254bb8, f_20) == 0x0, "R4uFrame_00254bb8.f_20");

struct R4uFrame_00254c2c {
    s32 f_20;
    s32 f_1c[3];
};
_Static_assert(offsetof(R4uFrame_00254c2c, f_20) == 0x0, "R4uFrame_00254c2c.f_20");
_Static_assert(offsetof(R4uFrame_00254c2c, f_1c) == 0x4, "R4uFrame_00254c2c.f_1c");

struct R4uFrame_00254ce8 {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00254ce8, f_20) == 0x0, "R4uFrame_00254ce8.f_20");
_Static_assert(offsetof(R4uFrame_00254ce8, f_1f) == 0x1, "R4uFrame_00254ce8.f_1f");
_Static_assert(offsetof(R4uFrame_00254ce8, f_1c) == 0x4, "R4uFrame_00254ce8.f_1c");
#endif

typedef void (*R4uFp_00254ce8_ptr)(void *, void *);

struct R4uVt_00254ce8_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_00254ce8_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00254ce8_object, f_108) == 0x108, "R4uVt_00254ce8_object.f_108");
#endif

struct R4uFrame_00255014 {
    u8 f_20[4];
    GT_PTR32(R4uObj_00255014_ptr) f_1c;
    u32 f_18[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00255014, f_20) == 0x0, "R4uFrame_00255014.f_20");
_Static_assert(offsetof(R4uFrame_00255014, f_1c) == 0x4, "R4uFrame_00255014.f_1c");
_Static_assert(offsetof(R4uFrame_00255014, f_18) == 0x8, "R4uFrame_00255014.f_18");
#endif

struct R4uFrame_0025526c {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_0025526c, f_30) == 0x0, "R4uFrame_0025526c.f_30");

struct R4uFrame_002553b8 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_002553b8, f_20) == 0x0, "R4uFrame_002553b8.f_20");

typedef u64 (*R4uVfn_00255434_1)(void *);

struct R4uVt_00255434_object3 {
    u8 pad_0[64];
    GT_FNPTR32(R4uVfn_00255434_1) f_40;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00255434_object3, f_40) == 0x40, "R4uVt_00255434_object3.f_40");
#endif

struct R4uFrame_002554a8 {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002554a8, f_20) == 0x0, "R4uFrame_002554a8.f_20");
_Static_assert(offsetof(R4uFrame_002554a8, f_1f) == 0x1, "R4uFrame_002554a8.f_1f");
_Static_assert(offsetof(R4uFrame_002554a8, f_1c) == 0x4, "R4uFrame_002554a8.f_1c");
#endif

typedef void (*R4uFp_002554a8_ptr)(void *, void *);

struct R4uVt_002554a8_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_002554a8_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002554a8_object, f_108) == 0x108, "R4uVt_002554a8_object.f_108");
#endif

typedef u32 (*R4uVfn_002558fc_1)(void *);

struct R4uVt_002558fc_object3 {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_002558fc_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002558fc_object3, f_3c) == 0x3c, "R4uVt_002558fc_object3.f_3c");
#endif

struct R4uFrame_0025596c {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_0025596c, f_20) == 0x0, "R4uFrame_0025596c.f_20");
_Static_assert(offsetof(R4uFrame_0025596c, f_1f) == 0x1, "R4uFrame_0025596c.f_1f");
_Static_assert(offsetof(R4uFrame_0025596c, f_1c) == 0x4, "R4uFrame_0025596c.f_1c");
#endif

typedef void (*R4uFp_0025596c_ptr)(void *, void *);

struct R4uVt_0025596c_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_0025596c_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025596c_object, f_108) == 0x108, "R4uVt_0025596c_object.f_108");
#endif

struct R4uFrame_00255d4c {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00255d4c, f_20) == 0x0, "R4uFrame_00255d4c.f_20");

typedef float (*R4uVfn_00255dc4_1)(void *);

struct R4uVt_00255dc4_object3 {
    u8 pad_0[84];
    GT_FNPTR32(R4uVfn_00255dc4_1) f_54;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00255dc4_object3, f_54) == 0x54, "R4uVt_00255dc4_object3.f_54");
#endif

struct R4uFrame_00255e34 {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00255e34, f_20) == 0x0, "R4uFrame_00255e34.f_20");
_Static_assert(offsetof(R4uFrame_00255e34, f_1f) == 0x1, "R4uFrame_00255e34.f_1f");
_Static_assert(offsetof(R4uFrame_00255e34, f_1c) == 0x4, "R4uFrame_00255e34.f_1c");
#endif

typedef void (*R4uFp_00255e34_ptr)(void *, void *);

struct R4uVt_00255e34_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_00255e34_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00255e34_object, f_108) == 0x108, "R4uVt_00255e34_object.f_108");
#endif

struct R4uFrame_00256214 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00256214, f_20) == 0x0, "R4uFrame_00256214.f_20");

typedef u8 (*R4uVfn_0025628c_1)(void *);

struct R4uVt_0025628c_object3 {
    u8 pad_0[52];
    GT_FNPTR32(R4uVfn_0025628c_1) f_34;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_0025628c_object3, f_34) == 0x34, "R4uVt_0025628c_object3.f_34");
#endif

struct R4uFrame_002562fc {
    u8 f_20;
    u8 f_1f[3];
    GT_PTR32(u8) f_1c[3];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_002562fc, f_20) == 0x0, "R4uFrame_002562fc.f_20");
_Static_assert(offsetof(R4uFrame_002562fc, f_1f) == 0x1, "R4uFrame_002562fc.f_1f");
_Static_assert(offsetof(R4uFrame_002562fc, f_1c) == 0x4, "R4uFrame_002562fc.f_1c");
#endif

typedef void (*R4uFp_002562fc_ptr)(void *, void *);

struct R4uVt_002562fc_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_002562fc_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002562fc_object, f_108) == 0x108, "R4uVt_002562fc_object.f_108");
#endif

typedef void (*R4uVfn_00256544_1)(void *, u32);

struct R4uVt_00256544_ptr {
    u8 pad_0[348];
    GT_FNPTR32(R4uVfn_00256544_1) f_15c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00256544_ptr, f_15c) == 0x15c, "R4uVt_00256544_ptr.f_15c");
#endif

struct R4uFrame_00256764 {
    u32 f_20[4];
};
_Static_assert(offsetof(R4uFrame_00256764, f_20) == 0x0, "R4uFrame_00256764.f_20");

struct R4uFrame_002567d4 {
    u32 f_20;
    u8 f_1c[12];
};
_Static_assert(offsetof(R4uFrame_002567d4, f_20) == 0x0, "R4uFrame_002567d4.f_20");
_Static_assert(offsetof(R4uFrame_002567d4, f_1c) == 0x4, "R4uFrame_002567d4.f_1c");

struct R4uFrame_00256828 {
    GT_PTR32(R4uObjNest_00256828_1) f_30;
    u32 f_2c;
    GT_PTR32(u8) f_28[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00256828, f_30) == 0x0, "R4uFrame_00256828.f_30");
_Static_assert(offsetof(R4uFrame_00256828, f_2c) == 0x4, "R4uFrame_00256828.f_2c");
_Static_assert(offsetof(R4uFrame_00256828, f_28) == 0x8, "R4uFrame_00256828.f_28");
#endif

typedef u32 (*R4uVfn_00256828_1)(void *);

struct R4uVt_00256828_ptr {
    u8 pad_0[60];
    GT_FNPTR32(R4uVfn_00256828_1) f_3c;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00256828_ptr, f_3c) == 0x3c, "R4uVt_00256828_ptr.f_3c");
#endif

struct R4uFrame_00256924 {
    u8 f_40;
    u8 f_3f[3];
    GT_PTR32(u8) f_3c;
    u8 f_38[24];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00256924, f_40) == 0x0, "R4uFrame_00256924.f_40");
_Static_assert(offsetof(R4uFrame_00256924, f_3f) == 0x1, "R4uFrame_00256924.f_3f");
_Static_assert(offsetof(R4uFrame_00256924, f_3c) == 0x4, "R4uFrame_00256924.f_3c");
_Static_assert(offsetof(R4uFrame_00256924, f_38) == 0x8, "R4uFrame_00256924.f_38");
#endif

struct R4uFrame_00256a18 {
    u8 f_30;
    u8 f_2f[3];
    GT_PTR32(u8) f_2c;
    GT_PTR32(void) f_28;
    u32 f_24;
    GT_PTR32(void) f_20;
    u32 f_1c;
    u8 pad_end[8];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00256a18, f_30) == 0x0, "R4uFrame_00256a18.f_30");
_Static_assert(offsetof(R4uFrame_00256a18, f_2f) == 0x1, "R4uFrame_00256a18.f_2f");
_Static_assert(offsetof(R4uFrame_00256a18, f_2c) == 0x4, "R4uFrame_00256a18.f_2c");
_Static_assert(offsetof(R4uFrame_00256a18, f_28) == 0x8, "R4uFrame_00256a18.f_28");
_Static_assert(offsetof(R4uFrame_00256a18, f_24) == 0xc, "R4uFrame_00256a18.f_24");
_Static_assert(offsetof(R4uFrame_00256a18, f_20) == 0x10, "R4uFrame_00256a18.f_20");
_Static_assert(offsetof(R4uFrame_00256a18, f_1c) == 0x14, "R4uFrame_00256a18.f_1c");
#endif

typedef void (*R4uFp_00256a18_ptr)(void *, void *);

struct R4uVt_00256a18_object {
    u8 pad_0[264];
    GT_FNPTR32(R4uFp_00256a18_ptr) f_108;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00256a18_object, f_108) == 0x108, "R4uVt_00256a18_object.f_108");
#endif

struct R4uFrame_00256b64 {
    u8 f_40[4];
    s32 f_3c[3];
};
_Static_assert(offsetof(R4uFrame_00256b64, f_40) == 0x0, "R4uFrame_00256b64.f_40");
_Static_assert(offsetof(R4uFrame_00256b64, f_3c) == 0x4, "R4uFrame_00256b64.f_3c");

typedef s32 (*R4uVfn_00256b64_1)(void *, void *, void *);

typedef u32 (*R4uVfn_00256b64_2)(void *);

typedef void (*R4uVfn_00256b64_3)(void *, void *, u32);

struct R4uVt_00256b64_ptr {
    u8 pad_0[120];
    GT_FNPTR32(R4uVfn_00256b64_1) f_78;
    GT_FNPTR32(R4uVfn_00256b64_2) f_7c;
    u8 pad_80[4];
    GT_FNPTR32(R4uVfn_00256b64_3) f_84;
    u8 pad_88[152];
    GT_FNPTR32(R4uVfn_00256b64_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00256b64_ptr, f_78) == 0x78, "R4uVt_00256b64_ptr.f_78");
_Static_assert(offsetof(R4uVt_00256b64_ptr, f_7c) == 0x7c, "R4uVt_00256b64_ptr.f_7c");
_Static_assert(offsetof(R4uVt_00256b64_ptr, f_84) == 0x84, "R4uVt_00256b64_ptr.f_84");
_Static_assert(offsetof(R4uVt_00256b64_ptr, f_120) == 0x120, "R4uVt_00256b64_ptr.f_120");
#endif

struct R4uFrame_00257070 {
    u8 f_50[4];
    GT_PTR32(R4uObj_00257070_ptr) f_4c[3];
    GT_PTR32(R4uObj_00257070_ptr) f_40;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00257070, f_50) == 0x0, "R4uFrame_00257070.f_50");
_Static_assert(offsetof(R4uFrame_00257070, f_4c) == 0x4, "R4uFrame_00257070.f_4c");
_Static_assert(offsetof(R4uFrame_00257070, f_40) == 0x10, "R4uFrame_00257070.f_40");
#endif

typedef void (*R4uFp_00257070_ptr3)(void *, u32, u32, u32);

typedef s32 (*R4uVfn_00257070_1)(void *);

typedef u32 (*R4uVfn_00257070_2)(void *, u32);

typedef u32 (*R4uVfn_00257070_3)(void *);

typedef void (*R4uVfn_00257070_4)(void *, void *, u32);

struct R4uVt_00257070_object2 {
    u8 pad_0[224];
    GT_FNPTR32(R4uFp_00257070_ptr3) f_e0;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00257070_object2, f_e0) == 0xe0, "R4uVt_00257070_object2.f_e0");
#endif

struct R4uVt_00257070_ptr {
    u8 pad_0[120];
    GT_FNPTR32(R4uVfn_00257070_1) f_78;
    GT_FNPTR32(R4uVfn_00257070_3) f_7c;
    u8 pad_80[84];
    GT_FNPTR32(R4uVfn_00257070_1) f_d4;
    GT_FNPTR32(R4uVfn_00257070_3) f_d8;
    GT_FNPTR32(R4uVfn_00257070_2) f_dc;
    u8 pad_e0[20];
    GT_FNPTR32(R4uFp_00257070_ptr3) f_f4;
    u8 pad_f8[40];
    GT_FNPTR32(R4uVfn_00257070_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00257070_ptr, f_78) == 0x78, "R4uVt_00257070_ptr.f_78");
_Static_assert(offsetof(R4uVt_00257070_ptr, f_7c) == 0x7c, "R4uVt_00257070_ptr.f_7c");
_Static_assert(offsetof(R4uVt_00257070_ptr, f_d4) == 0xd4, "R4uVt_00257070_ptr.f_d4");
_Static_assert(offsetof(R4uVt_00257070_ptr, f_d8) == 0xd8, "R4uVt_00257070_ptr.f_d8");
_Static_assert(offsetof(R4uVt_00257070_ptr, f_dc) == 0xdc, "R4uVt_00257070_ptr.f_dc");
_Static_assert(offsetof(R4uVt_00257070_ptr, f_f4) == 0xf4, "R4uVt_00257070_ptr.f_f4");
_Static_assert(offsetof(R4uVt_00257070_ptr, f_120) == 0x120, "R4uVt_00257070_ptr.f_120");
#endif

struct R4uVt_00257070_ptr2 {
    u8 pad_0[132];
    GT_FNPTR32(R4uVfn_00257070_4) f_84;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_00257070_ptr2, f_84) == 0x84, "R4uVt_00257070_ptr2.f_84");
#endif

struct R4uFrame_002572d0 {
    s32 f_40[4];
};
_Static_assert(offsetof(R4uFrame_002572d0, f_40) == 0x0, "R4uFrame_002572d0.f_40");

typedef s32 (*R4uVfn_002572d0_1)(void *);

struct R4uVt_002572d0_ptr {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_002572d0_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002572d0_ptr, f_120) == 0x120, "R4uVt_002572d0_ptr.f_120");
#endif

struct R4uFrame_002573f0 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_002573f0, f_30) == 0x0, "R4uFrame_002573f0.f_30");

typedef s32 (*R4uVfn_002573f0_1)(void *);

struct R4uVt_002573f0_ptr {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_002573f0_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002573f0_ptr, f_120) == 0x120, "R4uVt_002573f0_ptr.f_120");
#endif

struct R4uFrame_002574d8 {
    s32 f_30[4];
};
_Static_assert(offsetof(R4uFrame_002574d8, f_30) == 0x0, "R4uFrame_002574d8.f_30");

typedef s32 (*R4uVfn_002574d8_1)(void *);

struct R4uVt_002574d8_ptr {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_002574d8_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002574d8_ptr, f_120) == 0x120, "R4uVt_002574d8_ptr.f_120");
#endif

struct R4uFrame_002575c0 {
    u8 f_30[16];
};
_Static_assert(offsetof(R4uFrame_002575c0, f_30) == 0x0, "R4uFrame_002575c0.f_30");

typedef s32 (*R4uVfn_002575c0_1)(void *);

struct R4uVt_002575c0_ptr {
    u8 pad_0[288];
    GT_FNPTR32(R4uVfn_002575c0_1) f_120;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002575c0_ptr, f_120) == 0x120, "R4uVt_002575c0_ptr.f_120");
#endif

struct R4uFrame_00257690 {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_00257690, f_20) == 0x0, "R4uFrame_00257690.f_20");

struct R4uFrame_0025770c {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_0025770c, f_20) == 0x0, "R4uFrame_0025770c.f_20");

struct R4uFrame_00257788 {
    GT_PTR32(void) f_30;
    u8 f_2c[4];
    u32 f_28[2];
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uFrame_00257788, f_30) == 0x0, "R4uFrame_00257788.f_30");
_Static_assert(offsetof(R4uFrame_00257788, f_2c) == 0x4, "R4uFrame_00257788.f_2c");
_Static_assert(offsetof(R4uFrame_00257788, f_28) == 0x8, "R4uFrame_00257788.f_28");
#endif

struct R4uFrame_002578ec {
    u8 f_20[16];
};
_Static_assert(offsetof(R4uFrame_002578ec, f_20) == 0x0, "R4uFrame_002578ec.f_20");

typedef u32 (*R4uVfn_002578ec_1)(void *, void *, void *, void *, void *, float, float, float);

struct R4uVt_002578ec_object2 {
    u8 pad_0[16];
    GT_FNPTR32(R4uVfn_002578ec_1) f_10;
};
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uVt_002578ec_object2, f_10) == 0x10, "R4uVt_002578ec_object2.f_10");
#endif

struct R4uFrame_00257d90 {
    u8 f_30[4];
    u32 f_2c[3];
};
_Static_assert(offsetof(R4uFrame_00257d90, f_30) == 0x0, "R4uFrame_00257d90.f_30");
_Static_assert(offsetof(R4uFrame_00257d90, f_2c) == 0x4, "R4uFrame_00257d90.f_2c");

struct R4uObj_0024f3cc_value {
    u8 pad_0[68];
    u32 f_44;
};

_Static_assert(offsetof(R4uObj_0024f3cc_value, f_44) == 0x44, "R4uObj_0024f3cc_value.f_44");

struct R4uObj_0024f3cc_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    u32 f_c;
    GT_PTR32(void) f_10;
    u32 f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f3cc_ptr, f_0) == 0x0, "R4uObj_0024f3cc_ptr.f_0");
_Static_assert(offsetof(R4uObj_0024f3cc_ptr, f_c) == 0xc, "R4uObj_0024f3cc_ptr.f_c");
_Static_assert(offsetof(R4uObj_0024f3cc_ptr, f_10) == 0x10, "R4uObj_0024f3cc_ptr.f_10");
_Static_assert(offsetof(R4uObj_0024f3cc_ptr, f_14) == 0x14, "R4uObj_0024f3cc_ptr.f_14");
#endif

struct R4uObj_0024f45c_value {
    u8 pad_0[68];
    GT_PTR32(R4uObj_0024f45c_tmp) f_44;
    u8 pad_48[12];
    union {
        u32 f_54;
        GT_PTR32(void) f_54_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f45c_value, f_44) == 0x44, "R4uObj_0024f45c_value.f_44");
_Static_assert(offsetof(R4uObj_0024f45c_value, f_54) == 0x54, "R4uObj_0024f45c_value.f_54");
#endif

struct R4uObj_0024f45c_tmp {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0024f45c_tmp, f_14) == 0x14, "R4uObj_0024f45c_tmp.f_14");

struct R4uObj_0024f45c_ptr {
    GT_PTR32(R4uVt_0024f45c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f45c_ptr, f_0) == 0x0, "R4uObj_0024f45c_ptr.f_0");
#endif

struct R4uObj_0024f5a4_value {
    u8 pad_0[76];
    GT_PTR32(void) f_4c;
    u8 pad_50[4];
    s32 f_54;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f5a4_value, f_4c) == 0x4c, "R4uObj_0024f5a4_value.f_4c");
_Static_assert(offsetof(R4uObj_0024f5a4_value, f_54) == 0x54, "R4uObj_0024f5a4_value.f_54");
#endif

struct R4uObj_0024f5a4_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[12];
    u32 f_10;
    u32 f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f5a4_ptr, f_0) == 0x0, "R4uObj_0024f5a4_ptr.f_0");
_Static_assert(offsetof(R4uObj_0024f5a4_ptr, f_10) == 0x10, "R4uObj_0024f5a4_ptr.f_10");
_Static_assert(offsetof(R4uObj_0024f5a4_ptr, f_14) == 0x14, "R4uObj_0024f5a4_ptr.f_14");
#endif

struct R4uObj_0024f5a4_tmp3 {
    u8 pad_0[16];
    u32 f_10;
    GT_PTR32(void) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f5a4_tmp3, f_10) == 0x10, "R4uObj_0024f5a4_tmp3.f_10");
_Static_assert(offsetof(R4uObj_0024f5a4_tmp3, f_14) == 0x14, "R4uObj_0024f5a4_tmp3.f_14");
#endif

struct R4uObjNest_0024f5a4_1 {
    u8 pad_0[20];
    u32 f_14;
};

_Static_assert(offsetof(R4uObjNest_0024f5a4_1, f_14) == 0x14, "R4uObjNest_0024f5a4_1.f_14");

struct R4uObj_0024f814_object4 {
    GT_PTR32(R4uObj_0024f814_ptr2) f_0;
    u8 pad_4[4];
    GT_PTR32(R4uObj_0024f814_ptr2) f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f814_object4, f_0) == 0x0, "R4uObj_0024f814_object4.f_0");
_Static_assert(offsetof(R4uObj_0024f814_object4, f_8) == 0x8, "R4uObj_0024f814_object4.f_8");
#endif

struct R4uObj_0024f814_ptr2 {
    GT_PTR32(R4uVt_0024f814_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f814_ptr2, f_0) == 0x0, "R4uObj_0024f814_ptr2.f_0");
#endif

struct R4uObj_0024f9ac_obj1 {
    GT_PTR32(R4uVt_0024f9ac_tmp) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f9ac_obj1, f_0) == 0x0, "R4uObj_0024f9ac_obj1.f_0");
#endif

struct R4uObj_0024f9ac_value {
    u8 pad_0[68];
    GT_PTR32(R4uObj_0024f9ac_tmp4) f_44;
    u8 pad_48[4];
    GT_PTR32(void) f_4c;
    u32 f_50;
    union {
        s32 f_54;
        u32 f_54_u32;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f9ac_value, f_44) == 0x44, "R4uObj_0024f9ac_value.f_44");
_Static_assert(offsetof(R4uObj_0024f9ac_value, f_4c) == 0x4c, "R4uObj_0024f9ac_value.f_4c");
_Static_assert(offsetof(R4uObj_0024f9ac_value, f_50) == 0x50, "R4uObj_0024f9ac_value.f_50");
_Static_assert(offsetof(R4uObj_0024f9ac_value, f_54) == 0x54, "R4uObj_0024f9ac_value.f_54");
#endif

struct R4uObj_0024f9ac_tmp4 {
    u8 pad_0[20];
    union {
        u32 f_14;
        GT_PTR32(void) f_14_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f9ac_tmp4, f_14) == 0x14, "R4uObj_0024f9ac_tmp4.f_14");
#endif

struct R4uObj_0024f9ac_tmp {
    u8 pad_0[16];
    u32 f_10;
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0024f9ac_tmp, f_10) == 0x10, "R4uObj_0024f9ac_tmp.f_10");
_Static_assert(offsetof(R4uObj_0024f9ac_tmp, f_14) == 0x14, "R4uObj_0024f9ac_tmp.f_14");

struct R4uObj_0024f9ac_ptr {
    GT_PTR32(R4uVt_0024f9ac_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024f9ac_ptr, f_0) == 0x0, "R4uObj_0024f9ac_ptr.f_0");
#endif

struct R4uObj_0024fc58_obj1 {
    GT_PTR32(R4uVt_0024fc58_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024fc58_obj1, f_0) == 0x0, "R4uObj_0024fc58_obj1.f_0");
#endif

struct R4uObj_0024fc58_object4 {
    GT_PTR32(R4uObj_0024fc58_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024fc58_object4, f_0) == 0x0, "R4uObj_0024fc58_object4.f_0");
#endif

struct R4uObj_0024fc58_ptr {
    GT_PTR32(R4uVt_0024fc58_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024fc58_ptr, f_0) == 0x0, "R4uObj_0024fc58_ptr.f_0");
#endif

struct R4uObj_0024fd4c_object {
    GT_PTR32(R4uVt_0024fd4c_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024fd4c_object, f_0) == 0x0, "R4uObj_0024fd4c_object.f_0");
_Static_assert(offsetof(R4uObj_0024fd4c_object, f_38) == 0x38, "R4uObj_0024fd4c_object.f_38");
#endif

struct R4uObj_0024feb0_value {
    u8 pad_0[68];
    GT_PTR32(R4uObj_0024feb0_tmp3) f_44;
    u8 pad_48[4];
    GT_PTR32(void) f_4c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024feb0_value, f_44) == 0x44, "R4uObj_0024feb0_value.f_44");
_Static_assert(offsetof(R4uObj_0024feb0_value, f_4c) == 0x4c, "R4uObj_0024feb0_value.f_4c");
#endif

struct R4uObj_0024feb0_tmp3 {
    u8 pad_0[16];
    GT_PTR32(void) f_10;
    GT_PTR32(R4uObj_0024feb0_tmp) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024feb0_tmp3, f_10) == 0x10, "R4uObj_0024feb0_tmp3.f_10");
_Static_assert(offsetof(R4uObj_0024feb0_tmp3, f_14) == 0x14, "R4uObj_0024feb0_tmp3.f_14");
#endif

struct R4uObj_0024feb0_tmp {
    u8 pad_0[12];
    u32 f_c;
    u8 pad_10[4];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0024feb0_tmp, f_c) == 0xc, "R4uObj_0024feb0_tmp.f_c");
_Static_assert(offsetof(R4uObj_0024feb0_tmp, f_14) == 0x14, "R4uObj_0024feb0_tmp.f_14");

struct R4uObj_0024feb0_tmp4 {
    u8 pad_0[20];
    s32 f_14;
};

_Static_assert(offsetof(R4uObj_0024feb0_tmp4, f_14) == 0x14, "R4uObj_0024feb0_tmp4.f_14");

struct R4uObj_0024feb0_ptr {
    GT_PTR32(R4uVt_0024feb0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0024feb0_ptr, f_0) == 0x0, "R4uObj_0024feb0_ptr.f_0");
#endif

struct R4uObj_00250718_value {
    u8 pad_0[68];
    GT_PTR32(R4uObj_00250718_tmp4) f_44;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250718_value, f_44) == 0x44, "R4uObj_00250718_value.f_44");
#endif

struct R4uObj_00250718_tmp4 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00250718_tmp) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250718_tmp4, f_14) == 0x14, "R4uObj_00250718_tmp4.f_14");
#endif

struct R4uObj_00250718_tmp {
    u8 pad_0[12];
    GT_PTR32(R4uObj_00250718_tmp) f_c;
    s32 f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250718_tmp, f_c) == 0xc, "R4uObj_00250718_tmp.f_c");
_Static_assert(offsetof(R4uObj_00250718_tmp, f_10) == 0x10, "R4uObj_00250718_tmp.f_10");
#endif

struct R4uObj_00250718_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00250718_tmp) f_18;
    GT_PTR32(R4uObj_00250718_tmp) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250718_value2, f_18) == 0x18, "R4uObj_00250718_value2.f_18");
_Static_assert(offsetof(R4uObj_00250718_value2, f_1c) == 0x1c, "R4uObj_00250718_value2.f_1c");
#endif

struct R4uObjNest_00250718_1 {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObjNest_00250718_1, f_c) == 0xc, "R4uObjNest_00250718_1.f_c");

struct R4uObj_00250830_tmp {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00250830_tmp) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250830_tmp, f_14) == 0x14, "R4uObj_00250830_tmp.f_14");
#endif

struct R4uObj_00250830_tmp2 {
    u8 pad_0[12];
    GT_PTR32(R4uObj_00250830_tmp2) f_c;
    s32 f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250830_tmp2, f_c) == 0xc, "R4uObj_00250830_tmp2.f_c");
_Static_assert(offsetof(R4uObj_00250830_tmp2, f_10) == 0x10, "R4uObj_00250830_tmp2.f_10");
#endif

struct R4uObj_00250830_value3 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00250830_tmp2) f_18;
    GT_PTR32(R4uObj_00250830_tmp2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250830_value3, f_18) == 0x18, "R4uObj_00250830_value3.f_18");
_Static_assert(offsetof(R4uObj_00250830_value3, f_1c) == 0x1c, "R4uObj_00250830_value3.f_1c");
#endif

struct R4uObjNest_00250830_1 {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObjNest_00250830_1, f_c) == 0xc, "R4uObjNest_00250830_1.f_c");

struct R4uObj_00250958_tmp {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00250958_tmp) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250958_tmp, f_14) == 0x14, "R4uObj_00250958_tmp.f_14");
#endif

struct R4uObj_00250958_tmp2 {
    u8 pad_0[12];
    GT_PTR32(R4uObj_00250958_tmp2) f_c;
    s32 f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250958_tmp2, f_c) == 0xc, "R4uObj_00250958_tmp2.f_c");
_Static_assert(offsetof(R4uObj_00250958_tmp2, f_10) == 0x10, "R4uObj_00250958_tmp2.f_10");
#endif

struct R4uObj_00250958_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00250958_tmp2) f_18;
    GT_PTR32(R4uObj_00250958_tmp2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250958_value2, f_18) == 0x18, "R4uObj_00250958_value2.f_18");
_Static_assert(offsetof(R4uObj_00250958_value2, f_1c) == 0x1c, "R4uObj_00250958_value2.f_1c");
#endif

struct R4uObjNest_00250958_1 {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObjNest_00250958_1, f_c) == 0xc, "R4uObjNest_00250958_1.f_c");

struct R4uObj_00250a58_tmp {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00250a58_tmp) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250a58_tmp, f_14) == 0x14, "R4uObj_00250a58_tmp.f_14");
#endif

struct R4uObj_00250a58_tmp2 {
    u8 pad_0[12];
    GT_PTR32(R4uObj_00250a58_tmp2) f_c;
    s32 f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250a58_tmp2, f_c) == 0xc, "R4uObj_00250a58_tmp2.f_c");
_Static_assert(offsetof(R4uObj_00250a58_tmp2, f_10) == 0x10, "R4uObj_00250a58_tmp2.f_10");
#endif

struct R4uObj_00250a58_value3 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00250a58_tmp2) f_18;
    GT_PTR32(R4uObj_00250a58_tmp2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250a58_value3, f_18) == 0x18, "R4uObj_00250a58_value3.f_18");
_Static_assert(offsetof(R4uObj_00250a58_value3, f_1c) == 0x1c, "R4uObj_00250a58_value3.f_1c");
#endif

struct R4uObjNest_00250a58_1 {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObjNest_00250a58_1, f_c) == 0xc, "R4uObjNest_00250a58_1.f_c");

struct R4uObj_00250ed4_object {
    GT_PTR32(void) f_0;
    u8 pad_4[56];
    u32 f_3c;
    u32 f_40;
    GT_PTR32(void) f_44;
    GT_PTR32(void) f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u8 f_58;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250ed4_object, f_0) == 0x0, "R4uObj_00250ed4_object.f_0");
_Static_assert(offsetof(R4uObj_00250ed4_object, f_3c) == 0x3c, "R4uObj_00250ed4_object.f_3c");
_Static_assert(offsetof(R4uObj_00250ed4_object, f_40) == 0x40, "R4uObj_00250ed4_object.f_40");
_Static_assert(offsetof(R4uObj_00250ed4_object, f_44) == 0x44, "R4uObj_00250ed4_object.f_44");
_Static_assert(offsetof(R4uObj_00250ed4_object, f_48) == 0x48, "R4uObj_00250ed4_object.f_48");
_Static_assert(offsetof(R4uObj_00250ed4_object, f_4c) == 0x4c, "R4uObj_00250ed4_object.f_4c");
_Static_assert(offsetof(R4uObj_00250ed4_object, f_50) == 0x50, "R4uObj_00250ed4_object.f_50");
_Static_assert(offsetof(R4uObj_00250ed4_object, f_54) == 0x54, "R4uObj_00250ed4_object.f_54");
_Static_assert(offsetof(R4uObj_00250ed4_object, f_58) == 0x58, "R4uObj_00250ed4_object.f_58");
#endif

struct R4uObj_00250f3c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[56];
    u32 f_3c;
    u32 f_40;
    GT_PTR32(void) f_44;
    GT_PTR32(void) f_48;
    u32 f_4c;
    u32 f_50;
    u32 f_54;
    u8 f_58;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00250f3c_object, f_0) == 0x0, "R4uObj_00250f3c_object.f_0");
_Static_assert(offsetof(R4uObj_00250f3c_object, f_3c) == 0x3c, "R4uObj_00250f3c_object.f_3c");
_Static_assert(offsetof(R4uObj_00250f3c_object, f_40) == 0x40, "R4uObj_00250f3c_object.f_40");
_Static_assert(offsetof(R4uObj_00250f3c_object, f_44) == 0x44, "R4uObj_00250f3c_object.f_44");
_Static_assert(offsetof(R4uObj_00250f3c_object, f_48) == 0x48, "R4uObj_00250f3c_object.f_48");
_Static_assert(offsetof(R4uObj_00250f3c_object, f_4c) == 0x4c, "R4uObj_00250f3c_object.f_4c");
_Static_assert(offsetof(R4uObj_00250f3c_object, f_50) == 0x50, "R4uObj_00250f3c_object.f_50");
_Static_assert(offsetof(R4uObj_00250f3c_object, f_54) == 0x54, "R4uObj_00250f3c_object.f_54");
_Static_assert(offsetof(R4uObj_00250f3c_object, f_58) == 0x58, "R4uObj_00250f3c_object.f_58");
#endif

struct R4uObj_00251058_object {
    GT_PTR32(void) f_0;
    u8 pad_4[60];
    u32 f_40;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251058_object, f_0) == 0x0, "R4uObj_00251058_object.f_0");
_Static_assert(offsetof(R4uObj_00251058_object, f_40) == 0x40, "R4uObj_00251058_object.f_40");
#endif

struct R4uObj_002510a0_object {
    GT_PTR32(void) f_0;
    u8 pad_4[60];
    u32 f_40;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002510a0_object, f_0) == 0x0, "R4uObj_002510a0_object.f_0");
_Static_assert(offsetof(R4uObj_002510a0_object, f_40) == 0x40, "R4uObj_002510a0_object.f_40");
#endif

struct R4uObj_002510e8_object {
    GT_PTR32(void) f_0;
    u8 pad_4[60];
    u32 f_40;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002510e8_object, f_0) == 0x0, "R4uObj_002510e8_object.f_0");
_Static_assert(offsetof(R4uObj_002510e8_object, f_40) == 0x40, "R4uObj_002510e8_object.f_40");
#endif

struct R4uObj_00251420_value2 {
    u8 pad_0[56];
    s32 f_38;
};

_Static_assert(offsetof(R4uObj_00251420_value2, f_38) == 0x38, "R4uObj_00251420_value2.f_38");

struct R4uObj_00251420_value3 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00251420_tmp) f_18;
    GT_PTR32(R4uObj_00251420_tmp) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251420_value3, f_18) == 0x18, "R4uObj_00251420_value3.f_18");
_Static_assert(offsetof(R4uObj_00251420_value3, f_1c) == 0x1c, "R4uObj_00251420_value3.f_1c");
#endif

struct R4uObj_00251420_tmp {
    u8 pad_0[12];
    GT_PTR32(R4uObj_00251420_tmp) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251420_tmp, f_c) == 0xc, "R4uObj_00251420_tmp.f_c");
#endif

struct R4uObj_002515f0_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    u32 f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002515f0_ptr, f_0) == 0x0, "R4uObj_002515f0_ptr.f_0");
_Static_assert(offsetof(R4uObj_002515f0_ptr, f_38) == 0x38, "R4uObj_002515f0_ptr.f_38");
#endif

struct R4uObj_00251690_value2 {
    u8 pad_0[56];
    s32 f_38;
};

_Static_assert(offsetof(R4uObj_00251690_value2, f_38) == 0x38, "R4uObj_00251690_value2.f_38");

struct R4uObj_00251690_value3 {
    u8 pad_0[24];
    GT_PTR32(R4uObjNest_00251690_1) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251690_value3, f_18) == 0x18, "R4uObj_00251690_value3.f_18");
_Static_assert(offsetof(R4uObj_00251690_value3, f_1c) == 0x1c, "R4uObj_00251690_value3.f_1c");
#endif

struct R4uObjNest_00251690_1 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObjNest_00251690_1, f_c) == 0xc, "R4uObjNest_00251690_1.f_c");
#endif

struct R4uObj_00251774_object {
    GT_PTR32(R4uVt_00251774_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251774_object, f_0) == 0x0, "R4uObj_00251774_object.f_0");
_Static_assert(offsetof(R4uObj_00251774_object, f_38) == 0x38, "R4uObj_00251774_object.f_38");
#endif

struct R4uObj_00251984_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251984_object2, f_0) == 0x0, "R4uObj_00251984_object2.f_0");
#endif

struct R4uObj_00251ad0_value3 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00251ad0_tmp) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251ad0_value3, f_18) == 0x18, "R4uObj_00251ad0_value3.f_18");
_Static_assert(offsetof(R4uObj_00251ad0_value3, f_1c) == 0x1c, "R4uObj_00251ad0_value3.f_1c");
#endif

struct R4uObj_00251ad0_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251ad0_tmp, f_c) == 0xc, "R4uObj_00251ad0_tmp.f_c");
#endif

struct R4uObj_00251b48_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00251b48_tmp) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251b48_value2, f_18) == 0x18, "R4uObj_00251b48_value2.f_18");
_Static_assert(offsetof(R4uObj_00251b48_value2, f_1c) == 0x1c, "R4uObj_00251b48_value2.f_1c");
#endif

struct R4uObj_00251b48_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251b48_tmp, f_c) == 0xc, "R4uObj_00251b48_tmp.f_c");
#endif

struct R4uObj_00251b48_object3 {
    GT_PTR32(R4uVt_00251b48_object3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251b48_object3, f_0) == 0x0, "R4uObj_00251b48_object3.f_0");
#endif

struct R4uObj_00251bb8_object {
    GT_PTR32(R4uVt_00251bb8_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00251bb8_object, f_0) == 0x0, "R4uObj_00251bb8_object.f_0");
_Static_assert(offsetof(R4uObj_00251bb8_object, f_38) == 0x38, "R4uObj_00251bb8_object.f_38");
#endif

struct R4uObj_0025229c_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_0025229c_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025229c_value, f_14) == 0x14, "R4uObj_0025229c_value.f_14");
#endif

struct R4uObj_0025229c_ptr {
    GT_PTR32(R4uVt_0025229c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025229c_ptr, f_0) == 0x0, "R4uObj_0025229c_ptr.f_0");
#endif

struct R4uObj_002522f0_value2 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_002522f0_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002522f0_value2, f_14) == 0x14, "R4uObj_002522f0_value2.f_14");
#endif

struct R4uObj_002522f0_ptr {
    GT_PTR32(R4uVt_002522f0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002522f0_ptr, f_0) == 0x0, "R4uObj_002522f0_ptr.f_0");
#endif

struct R4uObj_00252358_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252358_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252358_value, f_14) == 0x14, "R4uObj_00252358_value.f_14");
#endif

struct R4uObj_00252358_ptr {
    GT_PTR32(R4uVt_00252358_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252358_ptr, f_0) == 0x0, "R4uObj_00252358_ptr.f_0");
#endif

struct R4uObj_002523e8_value2 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_002523e8_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002523e8_value2, f_14) == 0x14, "R4uObj_002523e8_value2.f_14");
#endif

struct R4uObj_002523e8_ptr {
    GT_PTR32(R4uVt_002523e8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002523e8_ptr, f_0) == 0x0, "R4uObj_002523e8_ptr.f_0");
#endif

struct R4uObj_00252450_value2 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252450_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252450_value2, f_14) == 0x14, "R4uObj_00252450_value2.f_14");
#endif

struct R4uObj_00252450_ptr {
    GT_PTR32(R4uVt_00252450_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252450_ptr, f_0) == 0x0, "R4uObj_00252450_ptr.f_0");
#endif

struct R4uObj_002524c0_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_002524c0_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002524c0_value, f_14) == 0x14, "R4uObj_002524c0_value.f_14");
#endif

struct R4uObj_002524c0_ptr {
    GT_PTR32(R4uVt_002524c0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002524c0_ptr, f_0) == 0x0, "R4uObj_002524c0_ptr.f_0");
#endif

struct R4uObj_00252504_value2 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252504_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252504_value2, f_14) == 0x14, "R4uObj_00252504_value2.f_14");
#endif

struct R4uObj_00252504_ptr {
    GT_PTR32(R4uVt_00252504_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252504_ptr, f_0) == 0x0, "R4uObj_00252504_ptr.f_0");
#endif

struct R4uObj_0025257c_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_0025257c_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025257c_value, f_14) == 0x14, "R4uObj_0025257c_value.f_14");
#endif

struct R4uObj_0025257c_ptr {
    GT_PTR32(R4uVt_0025257c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025257c_ptr, f_0) == 0x0, "R4uObj_0025257c_ptr.f_0");
#endif

struct R4uObj_002525c0_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_002525c0_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002525c0_value, f_14) == 0x14, "R4uObj_002525c0_value.f_14");
#endif

struct R4uObj_002525c0_ptr {
    GT_PTR32(R4uVt_002525c0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002525c0_ptr, f_0) == 0x0, "R4uObj_002525c0_ptr.f_0");
#endif

struct R4uObj_00252630_value2 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252630_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252630_value2, f_14) == 0x14, "R4uObj_00252630_value2.f_14");
#endif

struct R4uObj_00252630_ptr {
    GT_PTR32(R4uVt_00252630_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252630_ptr, f_0) == 0x0, "R4uObj_00252630_ptr.f_0");
#endif

struct R4uObj_002526a8_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_002526a8_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002526a8_value, f_14) == 0x14, "R4uObj_002526a8_value.f_14");
#endif

struct R4uObj_002526a8_ptr {
    GT_PTR32(R4uVt_002526a8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002526a8_ptr, f_0) == 0x0, "R4uObj_002526a8_ptr.f_0");
#endif

struct R4uObj_0025270c_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_0025270c_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025270c_value, f_14) == 0x14, "R4uObj_0025270c_value.f_14");
#endif

struct R4uObj_0025270c_ptr {
    GT_PTR32(R4uVt_0025270c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025270c_ptr, f_0) == 0x0, "R4uObj_0025270c_ptr.f_0");
#endif

struct R4uObj_00252784_value2 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252784_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252784_value2, f_14) == 0x14, "R4uObj_00252784_value2.f_14");
#endif

struct R4uObj_00252784_ptr {
    GT_PTR32(R4uVt_00252784_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252784_ptr, f_0) == 0x0, "R4uObj_00252784_ptr.f_0");
#endif

struct R4uObj_00252824_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252824_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252824_value, f_14) == 0x14, "R4uObj_00252824_value.f_14");
#endif

struct R4uObj_00252824_ptr {
    GT_PTR32(R4uVt_00252824_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252824_ptr, f_0) == 0x0, "R4uObj_00252824_ptr.f_0");
#endif

struct R4uObj_00252884_value2 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252884_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252884_value2, f_14) == 0x14, "R4uObj_00252884_value2.f_14");
#endif

struct R4uObj_00252884_ptr {
    GT_PTR32(R4uVt_00252884_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252884_ptr, f_0) == 0x0, "R4uObj_00252884_ptr.f_0");
#endif

struct R4uObj_002528ec_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_002528ec_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002528ec_value, f_14) == 0x14, "R4uObj_002528ec_value.f_14");
#endif

struct R4uObj_002528ec_ptr {
    GT_PTR32(R4uVt_002528ec_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002528ec_ptr, f_0) == 0x0, "R4uObj_002528ec_ptr.f_0");
#endif

struct R4uObj_00252974_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252974_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252974_value, f_14) == 0x14, "R4uObj_00252974_value.f_14");
#endif

struct R4uObj_00252974_ptr {
    GT_PTR32(R4uVt_00252974_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252974_ptr, f_0) == 0x0, "R4uObj_00252974_ptr.f_0");
#endif

struct R4uObj_00252a24_obj1 {
    GT_PTR32(R4uVt_00252a24_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252a24_obj1, f_0) == 0x0, "R4uObj_00252a24_obj1.f_0");
#endif

struct R4uObj_00252a24_object2 {
    GT_PTR32(R4uVt_00252a24_object2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252a24_object2, f_0) == 0x0, "R4uObj_00252a24_object2.f_0");
#endif

struct R4uObj_00252bd4_object2 {
    GT_PTR32(R4uVt_00252bd4_object2) f_0;
    u8 pad_4[16];
    GT_PTR32(R4uObj_00252bd4_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252bd4_object2, f_0) == 0x0, "R4uObj_00252bd4_object2.f_0");
_Static_assert(offsetof(R4uObj_00252bd4_object2, f_14) == 0x14, "R4uObj_00252bd4_object2.f_14");
#endif

struct R4uObj_00252bd4_object3 {
    GT_PTR32(R4uObj_00252bd4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252bd4_object3, f_0) == 0x0, "R4uObj_00252bd4_object3.f_0");
#endif

struct R4uObj_00252bd4_ptr {
    GT_PTR32(R4uVt_00252bd4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252bd4_ptr, f_0) == 0x0, "R4uObj_00252bd4_ptr.f_0");
#endif

struct R4uObj_00252cd8_object {
    GT_PTR32(R4uVt_00252cd8_object) f_0;
    u8 pad_4[16];
    GT_PTR32(R4uObj_00252cd8_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252cd8_object, f_0) == 0x0, "R4uObj_00252cd8_object.f_0");
_Static_assert(offsetof(R4uObj_00252cd8_object, f_14) == 0x14, "R4uObj_00252cd8_object.f_14");
#endif

struct R4uObj_00252cd8_object2 {
    GT_PTR32(R4uObj_00252cd8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252cd8_object2, f_0) == 0x0, "R4uObj_00252cd8_object2.f_0");
#endif

struct R4uObj_00252cd8_ptr {
    GT_PTR32(R4uVt_00252cd8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252cd8_ptr, f_0) == 0x0, "R4uObj_00252cd8_ptr.f_0");
#endif

struct R4uObj_00252ddc_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252ddc_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252ddc_value, f_14) == 0x14, "R4uObj_00252ddc_value.f_14");
#endif

struct R4uObj_00252ddc_object2 {
    GT_PTR32(R4uObj_00252ddc_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252ddc_object2, f_0) == 0x0, "R4uObj_00252ddc_object2.f_0");
#endif

struct R4uObj_00252ddc_ptr {
    GT_PTR32(R4uVt_00252ddc_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252ddc_ptr, f_0) == 0x0, "R4uObj_00252ddc_ptr.f_0");
#endif

struct R4uObj_00252e8c_object3 {
    GT_PTR32(R4uObj_00252e8c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252e8c_object3, f_0) == 0x0, "R4uObj_00252e8c_object3.f_0");
#endif

struct R4uObj_00252e8c_ptr {
    GT_PTR32(R4uVt_00252e8c_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252e8c_ptr, f_0) == 0x0, "R4uObj_00252e8c_ptr.f_0");
#endif

struct R4uObj_00252f08_object2 {
    GT_PTR32(R4uObj_00252f08_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252f08_object2, f_0) == 0x0, "R4uObj_00252f08_object2.f_0");
#endif

struct R4uObj_00252f08_ptr {
    GT_PTR32(R4uVt_00252f08_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252f08_ptr, f_0) == 0x0, "R4uObj_00252f08_ptr.f_0");
#endif

struct R4uObj_00252f80_value2 {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00252f80_ptr2) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252f80_value2, f_14) == 0x14, "R4uObj_00252f80_value2.f_14");
#endif

struct R4uObj_00252f80_object3 {
    GT_PTR32(R4uObj_00252f80_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252f80_object3, f_0) == 0x0, "R4uObj_00252f80_object3.f_0");
#endif

struct R4uObj_00252f80_ptr2 {
    GT_PTR32(R4uVt_00252f80_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252f80_ptr2, f_0) == 0x0, "R4uObj_00252f80_ptr2.f_0");
#endif

struct R4uObj_00252f80_ptr {
    GT_PTR32(R4uVt_00252f80_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00252f80_ptr, f_0) == 0x0, "R4uObj_00252f80_ptr.f_0");
#endif

struct R4uObj_00253034_obj1 {
    GT_PTR32(R4uVt_00253034_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253034_obj1, f_0) == 0x0, "R4uObj_00253034_obj1.f_0");
#endif

struct R4uObj_00253034_object {
    GT_PTR32(R4uVt_00253034_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253034_object, f_0) == 0x0, "R4uObj_00253034_object.f_0");
#endif

struct R4uObj_002530c0_obj1 {
    GT_PTR32(R4uVt_002530c0_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002530c0_obj1, f_0) == 0x0, "R4uObj_002530c0_obj1.f_0");
#endif

struct R4uObj_002530c0_object {
    GT_PTR32(R4uVt_002530c0_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002530c0_object, f_0) == 0x0, "R4uObj_002530c0_object.f_0");
#endif

struct R4uObj_0025314c_obj1 {
    GT_PTR32(R4uVt_0025314c_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025314c_obj1, f_0) == 0x0, "R4uObj_0025314c_obj1.f_0");
#endif

struct R4uObj_0025314c_object {
    GT_PTR32(R4uVt_0025314c_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025314c_object, f_0) == 0x0, "R4uObj_0025314c_object.f_0");
#endif

struct R4uObj_002531d8_obj1 {
    GT_PTR32(R4uVt_002531d8_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002531d8_obj1, f_0) == 0x0, "R4uObj_002531d8_obj1.f_0");
#endif

struct R4uObj_002531d8_object {
    GT_PTR32(R4uVt_002531d8_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002531d8_object, f_0) == 0x0, "R4uObj_002531d8_object.f_0");
#endif

struct R4uObj_00253264_obj1 {
    GT_PTR32(R4uVt_00253264_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253264_obj1, f_0) == 0x0, "R4uObj_00253264_obj1.f_0");
#endif

struct R4uObj_00253264_object {
    GT_PTR32(R4uVt_00253264_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253264_object, f_0) == 0x0, "R4uObj_00253264_object.f_0");
#endif

struct R4uObj_00253304_obj1 {
    GT_PTR32(R4uVt_00253304_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253304_obj1, f_0) == 0x0, "R4uObj_00253304_obj1.f_0");
#endif

struct R4uObj_00253304_object {
    GT_PTR32(R4uVt_00253304_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253304_object, f_0) == 0x0, "R4uObj_00253304_object.f_0");
#endif

struct R4uObj_00253390_obj1 {
    GT_PTR32(R4uVt_00253390_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253390_obj1, f_0) == 0x0, "R4uObj_00253390_obj1.f_0");
#endif

struct R4uObj_00253390_object {
    GT_PTR32(R4uVt_00253390_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253390_object, f_0) == 0x0, "R4uObj_00253390_object.f_0");
#endif

struct R4uObj_0025341c_obj1 {
    GT_PTR32(R4uVt_0025341c_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025341c_obj1, f_0) == 0x0, "R4uObj_0025341c_obj1.f_0");
#endif

struct R4uObj_0025341c_object {
    GT_PTR32(R4uVt_0025341c_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025341c_object, f_0) == 0x0, "R4uObj_0025341c_object.f_0");
#endif

struct R4uObj_002534a8_obj1 {
    GT_PTR32(R4uVt_002534a8_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002534a8_obj1, f_0) == 0x0, "R4uObj_002534a8_obj1.f_0");
#endif

struct R4uObj_002534a8_object {
    GT_PTR32(R4uVt_002534a8_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002534a8_object, f_0) == 0x0, "R4uObj_002534a8_object.f_0");
#endif

struct R4uObj_00253548_obj1 {
    GT_PTR32(R4uVt_00253548_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253548_obj1, f_0) == 0x0, "R4uObj_00253548_obj1.f_0");
#endif

struct R4uObj_00253548_object {
    GT_PTR32(R4uVt_00253548_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253548_object, f_0) == 0x0, "R4uObj_00253548_object.f_0");
#endif

struct R4uObj_002535dc_obj1 {
    GT_PTR32(R4uVt_002535dc_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002535dc_obj1, f_0) == 0x0, "R4uObj_002535dc_obj1.f_0");
#endif

struct R4uObj_002535dc_object {
    GT_PTR32(R4uVt_002535dc_object) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002535dc_object, f_0) == 0x0, "R4uObj_002535dc_object.f_0");
#endif

struct R4uObj_0025367c_obj1 {
    GT_PTR32(R4uVt_0025367c_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025367c_obj1, f_0) == 0x0, "R4uObj_0025367c_obj1.f_0");
#endif

struct R4uObj_0025367c_object2 {
    GT_PTR32(R4uVt_0025367c_object2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025367c_object2, f_0) == 0x0, "R4uObj_0025367c_object2.f_0");
#endif

struct R4uObj_00253714_object {
    GT_PTR32(void) f_0;
    u8 pad_4[24];
    u32 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253714_object, f_0) == 0x0, "R4uObj_00253714_object.f_0");
_Static_assert(offsetof(R4uObj_00253714_object, f_1c) == 0x1c, "R4uObj_00253714_object.f_1c");
#endif

struct R4uObj_00253784_object {
    GT_PTR32(void) f_0;
    u8 pad_4[24];
    u32 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253784_object, f_0) == 0x0, "R4uObj_00253784_object.f_0");
_Static_assert(offsetof(R4uObj_00253784_object, f_1c) == 0x1c, "R4uObj_00253784_object.f_1c");
#endif

struct R4uObj_00253894_object4 {
    GT_PTR32(R4uObj_00253894_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253894_object4, f_0) == 0x0, "R4uObj_00253894_object4.f_0");
#endif

struct R4uObj_00253894_ptr {
    GT_PTR32(R4uVt_00253894_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253894_ptr, f_0) == 0x0, "R4uObj_00253894_ptr.f_0");
#endif

struct R4uObj_00253930_object4 {
    GT_PTR32(R4uObj_00253930_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253930_object4, f_0) == 0x0, "R4uObj_00253930_object4.f_0");
#endif

struct R4uObj_00253930_ptr {
    GT_PTR32(R4uVt_00253930_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253930_ptr, f_0) == 0x0, "R4uObj_00253930_ptr.f_0");
#endif

struct R4uObj_002539fc_value {
    u8 pad_0[28];
    union {
        s32 f_1c;
        u32 f_1c_u32;
    };
};

_Static_assert(offsetof(R4uObj_002539fc_value, f_1c) == 0x1c, "R4uObj_002539fc_value.f_1c");

struct R4uObj_00253bd4_object4 {
    GT_PTR32(R4uObj_00253bd4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253bd4_object4, f_0) == 0x0, "R4uObj_00253bd4_object4.f_0");
#endif

struct R4uObj_00253bd4_ptr {
    GT_PTR32(R4uVt_00253bd4_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253bd4_ptr, f_0) == 0x0, "R4uObj_00253bd4_ptr.f_0");
#endif

struct R4uObj_00253cb0_object4 {
    GT_PTR32(R4uObj_00253cb0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253cb0_object4, f_0) == 0x0, "R4uObj_00253cb0_object4.f_0");
#endif

struct R4uObj_00253cb0_ptr {
    GT_PTR32(R4uVt_00253cb0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253cb0_ptr, f_0) == 0x0, "R4uObj_00253cb0_ptr.f_0");
#endif

struct R4uObj_00253e50_obj1 {
    GT_PTR32(R4uVt_00253e50_obj1) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253e50_obj1, f_0) == 0x0, "R4uObj_00253e50_obj1.f_0");
#endif

struct R4uObj_00253fd4_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00253fd4_object, f_0) == 0x0, "R4uObj_00253fd4_object.f_0");
#endif

struct R4uObj_00254014_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254014_object, f_0) == 0x0, "R4uObj_00254014_object.f_0");
#endif

struct R4uObj_00254054_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254054_object, f_0) == 0x0, "R4uObj_00254054_object.f_0");
#endif

struct R4uObj_002540a4_object {
    GT_PTR32(R4uVt_002540a4_object) f_0;
    u8 pad_4[20];
    GT_PTR32(R4uObj_002540a4_tmp2) f_18;
    GT_PTR32(R4uObj_002540a4_tmp2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002540a4_object, f_0) == 0x0, "R4uObj_002540a4_object.f_0");
_Static_assert(offsetof(R4uObj_002540a4_object, f_18) == 0x18, "R4uObj_002540a4_object.f_18");
_Static_assert(offsetof(R4uObj_002540a4_object, f_1c) == 0x1c, "R4uObj_002540a4_object.f_1c");
#endif

struct R4uObj_002540a4_tmp2 {
    u8 pad_0[12];
    GT_PTR32(R4uObj_002540a4_tmp2) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002540a4_tmp2, f_c) == 0xc, "R4uObj_002540a4_tmp2.f_c");
#endif

struct R4uObj_00254118_object {
    GT_PTR32(R4uVt_00254118_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254118_object, f_0) == 0x0, "R4uObj_00254118_object.f_0");
_Static_assert(offsetof(R4uObj_00254118_object, f_38) == 0x38, "R4uObj_00254118_object.f_38");
#endif

struct R4uObj_00254394_object {
    GT_PTR32(void) f_0;
    u8 pad_4[24];
    u32 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254394_object, f_0) == 0x0, "R4uObj_00254394_object.f_0");
_Static_assert(offsetof(R4uObj_00254394_object, f_1c) == 0x1c, "R4uObj_00254394_object.f_1c");
#endif

struct R4uObj_00254394_object2 {
    GT_PTR32(R4uObj_00254394_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254394_object2, f_0) == 0x0, "R4uObj_00254394_object2.f_0");
#endif

struct R4uObj_00254394_ptr {
    GT_PTR32(R4uVt_00254394_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254394_ptr, f_0) == 0x0, "R4uObj_00254394_ptr.f_0");
#endif

struct R4uObj_00254518_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00254518_ptr) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254518_value, f_14) == 0x14, "R4uObj_00254518_value.f_14");
#endif

struct R4uObj_00254518_ptr {
    GT_PTR32(R4uVt_00254518_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254518_ptr, f_0) == 0x0, "R4uObj_00254518_ptr.f_0");
#endif

struct R4uObj_00254564_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00254564_ptr) f_14;
    GT_PTR32(R4uObj_00254564_tmp) f_18;
    GT_PTR32(R4uObj_00254564_tmp) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254564_value, f_14) == 0x14, "R4uObj_00254564_value.f_14");
_Static_assert(offsetof(R4uObj_00254564_value, f_18) == 0x18, "R4uObj_00254564_value.f_18");
_Static_assert(offsetof(R4uObj_00254564_value, f_1c) == 0x1c, "R4uObj_00254564_value.f_1c");
#endif

struct R4uObj_00254564_tmp {
    u8 pad_0[12];
    GT_PTR32(R4uObj_00254564_tmp) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254564_tmp, f_c) == 0xc, "R4uObj_00254564_tmp.f_c");
#endif

struct R4uObj_00254564_ptr {
    GT_PTR32(R4uVt_00254564_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254564_ptr, f_0) == 0x0, "R4uObj_00254564_ptr.f_0");
#endif

struct R4uObj_00254634_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00254634_ptr) f_14;
    GT_PTR32(R4uObjNest_00254634_1) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254634_value, f_14) == 0x14, "R4uObj_00254634_value.f_14");
_Static_assert(offsetof(R4uObj_00254634_value, f_18) == 0x18, "R4uObj_00254634_value.f_18");
_Static_assert(offsetof(R4uObj_00254634_value, f_1c) == 0x1c, "R4uObj_00254634_value.f_1c");
#endif

struct R4uObj_00254634_ptr {
    GT_PTR32(R4uVt_00254634_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254634_ptr, f_0) == 0x0, "R4uObj_00254634_ptr.f_0");
#endif

struct R4uObjNest_00254634_1 {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObjNest_00254634_1, f_c) == 0xc, "R4uObjNest_00254634_1.f_c");

struct R4uObj_00254794_value {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00254794_ptr) f_14;
    GT_PTR32(R4uObjNest_00254794_1) f_18;
    s32 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254794_value, f_14) == 0x14, "R4uObj_00254794_value.f_14");
_Static_assert(offsetof(R4uObj_00254794_value, f_18) == 0x18, "R4uObj_00254794_value.f_18");
_Static_assert(offsetof(R4uObj_00254794_value, f_1c) == 0x1c, "R4uObj_00254794_value.f_1c");
#endif

struct R4uObj_00254794_ptr {
    GT_PTR32(R4uVt_00254794_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254794_ptr, f_0) == 0x0, "R4uObj_00254794_ptr.f_0");
#endif

struct R4uObjNest_00254794_1 {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObjNest_00254794_1, f_c) == 0xc, "R4uObjNest_00254794_1.f_c");

struct R4uObj_00254928_value {
    u8 pad_0[56];
    union {
        u32 f_38;
        GT_PTR32(void) f_38_ptr;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254928_value, f_38) == 0x38, "R4uObj_00254928_value.f_38");
#endif

struct R4uObj_00254928_ptr {
    GT_PTR32(R4uVt_00254928_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254928_ptr, f_0) == 0x0, "R4uObj_00254928_ptr.f_0");
#endif

struct R4uObj_00254bb8_value {
    u8 pad_0[4];
    u32 f_4;
};

_Static_assert(offsetof(R4uObj_00254bb8_value, f_4) == 0x4, "R4uObj_00254bb8_value.f_4");

struct R4uObj_00254c2c_ptr {
    GT_PTR32(void) f_0;
    u32 f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254c2c_ptr, f_0) == 0x0, "R4uObj_00254c2c_ptr.f_0");
_Static_assert(offsetof(R4uObj_00254c2c_ptr, f_4) == 0x4, "R4uObj_00254c2c_ptr.f_4");
#endif

struct R4uObj_00254ce8_object {
    GT_PTR32(R4uVt_00254ce8_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254ce8_object, f_0) == 0x0, "R4uObj_00254ce8_object.f_0");
_Static_assert(offsetof(R4uObj_00254ce8_object, f_38) == 0x38, "R4uObj_00254ce8_object.f_38");
#endif

struct R4uObj_00254e68_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00254e68_tmp) f_18;
    GT_PTR32(R4uObj_00254e68_object3) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254e68_value2, f_18) == 0x18, "R4uObj_00254e68_value2.f_18");
_Static_assert(offsetof(R4uObj_00254e68_value2, f_1c) == 0x1c, "R4uObj_00254e68_value2.f_1c");
#endif

struct R4uObj_00254e68_tmp {
    u8 pad_0[12];
    GT_PTR32(R4uObj_00254e68_object3) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254e68_tmp, f_c) == 0xc, "R4uObj_00254e68_tmp.f_c");
#endif

struct R4uObj_00254e68_object3 {
    GT_PTR32(R4uObj_00254e68_tmp) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254e68_object3, f_0) == 0x0, "R4uObj_00254e68_object3.f_0");
#endif

struct R4uObj_00254fc8_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00254fc8_tmp) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254fc8_value2, f_18) == 0x18, "R4uObj_00254fc8_value2.f_18");
_Static_assert(offsetof(R4uObj_00254fc8_value2, f_1c) == 0x1c, "R4uObj_00254fc8_value2.f_1c");
#endif

struct R4uObj_00254fc8_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00254fc8_tmp, f_c) == 0xc, "R4uObj_00254fc8_tmp.f_c");
#endif

struct R4uObj_00255014_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[52];
    u32 f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255014_ptr, f_0) == 0x0, "R4uObj_00255014_ptr.f_0");
_Static_assert(offsetof(R4uObj_00255014_ptr, f_38) == 0x38, "R4uObj_00255014_ptr.f_38");
#endif

struct R4uObj_0025526c_object2 {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025526c_object2, f_0) == 0x0, "R4uObj_0025526c_object2.f_0");
#endif

struct R4uObj_002553b8_value3 {
    u8 pad_0[24];
    s32 f_18;
    s32 f_1c;
};

_Static_assert(offsetof(R4uObj_002553b8_value3, f_18) == 0x18, "R4uObj_002553b8_value3.f_18");
_Static_assert(offsetof(R4uObj_002553b8_value3, f_1c) == 0x1c, "R4uObj_002553b8_value3.f_1c");

struct R4uObj_00255434_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00255434_tmp) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255434_value2, f_18) == 0x18, "R4uObj_00255434_value2.f_18");
_Static_assert(offsetof(R4uObj_00255434_value2, f_1c) == 0x1c, "R4uObj_00255434_value2.f_1c");
#endif

struct R4uObj_00255434_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255434_tmp, f_c) == 0xc, "R4uObj_00255434_tmp.f_c");
#endif

struct R4uObj_00255434_object3 {
    GT_PTR32(R4uVt_00255434_object3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255434_object3, f_0) == 0x0, "R4uObj_00255434_object3.f_0");
#endif

struct R4uObj_002554a8_object {
    GT_PTR32(R4uVt_002554a8_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002554a8_object, f_0) == 0x0, "R4uObj_002554a8_object.f_0");
_Static_assert(offsetof(R4uObj_002554a8_object, f_38) == 0x38, "R4uObj_002554a8_object.f_38");
#endif

struct R4uObj_002558fc_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_002558fc_tmp2) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002558fc_value2, f_18) == 0x18, "R4uObj_002558fc_value2.f_18");
_Static_assert(offsetof(R4uObj_002558fc_value2, f_1c) == 0x1c, "R4uObj_002558fc_value2.f_1c");
#endif

struct R4uObj_002558fc_tmp2 {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002558fc_tmp2, f_c) == 0xc, "R4uObj_002558fc_tmp2.f_c");
#endif

struct R4uObj_002558fc_object3 {
    GT_PTR32(R4uVt_002558fc_object3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002558fc_object3, f_0) == 0x0, "R4uObj_002558fc_object3.f_0");
#endif

struct R4uObj_0025596c_object {
    GT_PTR32(R4uVt_0025596c_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025596c_object, f_0) == 0x0, "R4uObj_0025596c_object.f_0");
_Static_assert(offsetof(R4uObj_0025596c_object, f_38) == 0x38, "R4uObj_0025596c_object.f_38");
#endif

struct R4uObj_00255d4c_value3 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00255d4c_tmp) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255d4c_value3, f_18) == 0x18, "R4uObj_00255d4c_value3.f_18");
_Static_assert(offsetof(R4uObj_00255d4c_value3, f_1c) == 0x1c, "R4uObj_00255d4c_value3.f_1c");
#endif

struct R4uObj_00255d4c_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255d4c_tmp, f_c) == 0xc, "R4uObj_00255d4c_tmp.f_c");
#endif

struct R4uObj_00255dc4_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00255dc4_tmp) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255dc4_value2, f_18) == 0x18, "R4uObj_00255dc4_value2.f_18");
_Static_assert(offsetof(R4uObj_00255dc4_value2, f_1c) == 0x1c, "R4uObj_00255dc4_value2.f_1c");
#endif

struct R4uObj_00255dc4_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255dc4_tmp, f_c) == 0xc, "R4uObj_00255dc4_tmp.f_c");
#endif

struct R4uObj_00255dc4_object3 {
    GT_PTR32(R4uVt_00255dc4_object3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255dc4_object3, f_0) == 0x0, "R4uObj_00255dc4_object3.f_0");
#endif

struct R4uObj_00255e34_object {
    GT_PTR32(R4uVt_00255e34_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00255e34_object, f_0) == 0x0, "R4uObj_00255e34_object.f_0");
_Static_assert(offsetof(R4uObj_00255e34_object, f_38) == 0x38, "R4uObj_00255e34_object.f_38");
#endif

struct R4uObj_00256214_value3 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00256214_tmp) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256214_value3, f_18) == 0x18, "R4uObj_00256214_value3.f_18");
_Static_assert(offsetof(R4uObj_00256214_value3, f_1c) == 0x1c, "R4uObj_00256214_value3.f_1c");
#endif

struct R4uObj_00256214_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256214_tmp, f_c) == 0xc, "R4uObj_00256214_tmp.f_c");
#endif

struct R4uObj_0025628c_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_0025628c_tmp) f_18;
    GT_PTR32(void) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025628c_value2, f_18) == 0x18, "R4uObj_0025628c_value2.f_18");
_Static_assert(offsetof(R4uObj_0025628c_value2, f_1c) == 0x1c, "R4uObj_0025628c_value2.f_1c");
#endif

struct R4uObj_0025628c_tmp {
    u8 pad_0[12];
    GT_PTR32(void) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025628c_tmp, f_c) == 0xc, "R4uObj_0025628c_tmp.f_c");
#endif

struct R4uObj_0025628c_object3 {
    GT_PTR32(R4uVt_0025628c_object3) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025628c_object3, f_0) == 0x0, "R4uObj_0025628c_object3.f_0");
#endif

struct R4uObj_002562fc_object {
    GT_PTR32(R4uVt_002562fc_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002562fc_object, f_0) == 0x0, "R4uObj_002562fc_object.f_0");
_Static_assert(offsetof(R4uObj_002562fc_object, f_38) == 0x38, "R4uObj_002562fc_object.f_38");
#endif

struct R4uObj_002564c8_value {
    u8 pad_0[64];
    s8 f_40;
};

_Static_assert(offsetof(R4uObj_002564c8_value, f_40) == 0x40, "R4uObj_002564c8_value.f_40");

struct R4uObj_00256544_value {
    u8 pad_0[56];
    GT_PTR32(R4uObj_00256544_ptr) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256544_value, f_38) == 0x38, "R4uObj_00256544_value.f_38");
#endif

struct R4uObj_00256544_ptr {
    GT_PTR32(R4uVt_00256544_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256544_ptr, f_0) == 0x0, "R4uObj_00256544_ptr.f_0");
#endif

struct R4uObj_00256764_ptr {
    GT_PTR32(void) f_0;
    u8 pad_4[8];
    u8 f_c;
    u8 pad_d[3];
    u32 f_10;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256764_ptr, f_0) == 0x0, "R4uObj_00256764_ptr.f_0");
_Static_assert(offsetof(R4uObj_00256764_ptr, f_c) == 0xc, "R4uObj_00256764_ptr.f_c");
_Static_assert(offsetof(R4uObj_00256764_ptr, f_10) == 0x10, "R4uObj_00256764_ptr.f_10");
#endif

struct R4uObj_00256828_value4 {
    u8 pad_0[4];
    GT_PTR32(R4uObj_00256828_ptr) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256828_value4, f_4) == 0x4, "R4uObj_00256828_value4.f_4");
#endif

struct R4uObj_00256828_ptr {
    GT_PTR32(R4uVt_00256828_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256828_ptr, f_0) == 0x0, "R4uObj_00256828_ptr.f_0");
#endif

struct R4uObjNest_00256828_1 {
    u8 pad_0[60];
    u32 f_3c;
};

_Static_assert(offsetof(R4uObjNest_00256828_1, f_3c) == 0x3c, "R4uObjNest_00256828_1.f_3c");

struct R4uObj_00256924_value {
    u8 pad_0[56];
    s32 f_38;
    u32 f_3c;
};

_Static_assert(offsetof(R4uObj_00256924_value, f_38) == 0x38, "R4uObj_00256924_value.f_38");
_Static_assert(offsetof(R4uObj_00256924_value, f_3c) == 0x3c, "R4uObj_00256924_value.f_3c");

struct R4uObj_00256a18_object {
    GT_PTR32(R4uVt_00256a18_object) f_0;
    u8 pad_4[52];
    GT_PTR32(void) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256a18_object, f_0) == 0x0, "R4uObj_00256a18_object.f_0");
_Static_assert(offsetof(R4uObj_00256a18_object, f_38) == 0x38, "R4uObj_00256a18_object.f_38");
#endif

struct R4uObj_00256b64_object3 {
    GT_PTR32(R4uObj_00256b64_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256b64_object3, f_0) == 0x0, "R4uObj_00256b64_object3.f_0");
#endif

struct R4uObj_00256b64_value {
    u8 pad_0[56];
    GT_PTR32(R4uObj_00256b64_ptr) f_38;
    union {
        s32 f_3c;
        u32 f_3c_u32;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256b64_value, f_38) == 0x38, "R4uObj_00256b64_value.f_38");
_Static_assert(offsetof(R4uObj_00256b64_value, f_3c) == 0x3c, "R4uObj_00256b64_value.f_3c");
#endif

struct R4uObj_00256b64_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_00256b64_tmp2) f_18;
    GT_PTR32(R4uObj_00256b64_tmp2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256b64_value2, f_18) == 0x18, "R4uObj_00256b64_value2.f_18");
_Static_assert(offsetof(R4uObj_00256b64_value2, f_1c) == 0x1c, "R4uObj_00256b64_value2.f_1c");
#endif

struct R4uObj_00256b64_tmp2 {
    u8 pad_0[12];
    GT_PTR32(R4uObj_00256b64_tmp2) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256b64_tmp2, f_c) == 0xc, "R4uObj_00256b64_tmp2.f_c");
#endif

struct R4uObj_00256b64_ptr {
    GT_PTR32(R4uVt_00256b64_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00256b64_ptr, f_0) == 0x0, "R4uObj_00256b64_ptr.f_0");
#endif

struct R4uObj_00257070_object3 {
    GT_PTR32(R4uObj_00257070_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257070_object3, f_0) == 0x0, "R4uObj_00257070_object3.f_0");
#endif

struct R4uObj_00257070_value {
    u8 pad_0[56];
    GT_PTR32(R4uObj_00257070_ptr) f_38;
    u32 f_3c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257070_value, f_38) == 0x38, "R4uObj_00257070_value.f_38");
_Static_assert(offsetof(R4uObj_00257070_value, f_3c) == 0x3c, "R4uObj_00257070_value.f_3c");
#endif

struct R4uObj_00257070_object2 {
    GT_PTR32(R4uVt_00257070_object2) f_0;
    u8 pad_4[20];
    GT_PTR32(R4uObjNest_00257070_1) f_18;
    s32 f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257070_object2, f_0) == 0x0, "R4uObj_00257070_object2.f_0");
_Static_assert(offsetof(R4uObj_00257070_object2, f_18) == 0x18, "R4uObj_00257070_object2.f_18");
_Static_assert(offsetof(R4uObj_00257070_object2, f_1c) == 0x1c, "R4uObj_00257070_object2.f_1c");
#endif

struct R4uObj_00257070_ptr {
    GT_PTR32(R4uVt_00257070_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257070_ptr, f_0) == 0x0, "R4uObj_00257070_ptr.f_0");
#endif

struct R4uObj_00257070_ptr2 {
    GT_PTR32(R4uVt_00257070_ptr2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257070_ptr2, f_0) == 0x0, "R4uObj_00257070_ptr2.f_0");
#endif

struct R4uObjNest_00257070_1 {
    u8 pad_0[12];
    s32 f_c;
};

_Static_assert(offsetof(R4uObjNest_00257070_1, f_c) == 0xc, "R4uObjNest_00257070_1.f_c");

struct R4uObjNest_00257070_2 {
    u32 f_0;
};

_Static_assert(offsetof(R4uObjNest_00257070_2, f_0) == 0x0, "R4uObjNest_00257070_2.f_0");

struct R4uObj_002572d0_value {
    u8 pad_0[56];
    GT_PTR32(R4uObj_002572d0_ptr) f_38;
    union {
        s32 f_3c;
        u32 f_3c_u32;
    };
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002572d0_value, f_38) == 0x38, "R4uObj_002572d0_value.f_38");
_Static_assert(offsetof(R4uObj_002572d0_value, f_3c) == 0x3c, "R4uObj_002572d0_value.f_3c");
#endif

struct R4uObj_002572d0_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_002572d0_tmp2) f_18;
    GT_PTR32(R4uObj_002572d0_tmp2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002572d0_value2, f_18) == 0x18, "R4uObj_002572d0_value2.f_18");
_Static_assert(offsetof(R4uObj_002572d0_value2, f_1c) == 0x1c, "R4uObj_002572d0_value2.f_1c");
#endif

struct R4uObj_002572d0_tmp2 {
    u8 pad_0[12];
    GT_PTR32(R4uObj_002572d0_tmp2) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002572d0_tmp2, f_c) == 0xc, "R4uObj_002572d0_tmp2.f_c");
#endif

struct R4uObj_002572d0_ptr {
    GT_PTR32(R4uVt_002572d0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002572d0_ptr, f_0) == 0x0, "R4uObj_002572d0_ptr.f_0");
#endif

struct R4uObj_002573f0_value2 {
    u8 pad_0[56];
    GT_PTR32(R4uObj_002573f0_ptr) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002573f0_value2, f_38) == 0x38, "R4uObj_002573f0_value2.f_38");
#endif

struct R4uObj_002573f0_value3 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_002573f0_tmp2) f_18;
    GT_PTR32(R4uObj_002573f0_tmp2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002573f0_value3, f_18) == 0x18, "R4uObj_002573f0_value3.f_18");
_Static_assert(offsetof(R4uObj_002573f0_value3, f_1c) == 0x1c, "R4uObj_002573f0_value3.f_1c");
#endif

struct R4uObj_002573f0_tmp2 {
    u8 pad_0[12];
    GT_PTR32(R4uObj_002573f0_tmp2) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002573f0_tmp2, f_c) == 0xc, "R4uObj_002573f0_tmp2.f_c");
#endif

struct R4uObj_002573f0_ptr {
    GT_PTR32(R4uVt_002573f0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002573f0_ptr, f_0) == 0x0, "R4uObj_002573f0_ptr.f_0");
#endif

struct R4uObj_002574d8_value {
    u8 pad_0[56];
    GT_PTR32(R4uObj_002574d8_ptr) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002574d8_value, f_38) == 0x38, "R4uObj_002574d8_value.f_38");
#endif

struct R4uObj_002574d8_value2 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_002574d8_tmp2) f_18;
    GT_PTR32(R4uObj_002574d8_tmp2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002574d8_value2, f_18) == 0x18, "R4uObj_002574d8_value2.f_18");
_Static_assert(offsetof(R4uObj_002574d8_value2, f_1c) == 0x1c, "R4uObj_002574d8_value2.f_1c");
#endif

struct R4uObj_002574d8_tmp2 {
    u8 pad_0[12];
    GT_PTR32(R4uObj_002574d8_tmp2) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002574d8_tmp2, f_c) == 0xc, "R4uObj_002574d8_tmp2.f_c");
#endif

struct R4uObj_002574d8_ptr {
    GT_PTR32(R4uVt_002574d8_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002574d8_ptr, f_0) == 0x0, "R4uObj_002574d8_ptr.f_0");
#endif

struct R4uObj_002575c0_value2 {
    u8 pad_0[56];
    GT_PTR32(R4uObj_002575c0_ptr) f_38;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002575c0_value2, f_38) == 0x38, "R4uObj_002575c0_value2.f_38");
#endif

struct R4uObj_002575c0_value3 {
    u8 pad_0[24];
    GT_PTR32(R4uObj_002575c0_tmp2) f_18;
    GT_PTR32(R4uObj_002575c0_tmp2) f_1c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002575c0_value3, f_18) == 0x18, "R4uObj_002575c0_value3.f_18");
_Static_assert(offsetof(R4uObj_002575c0_value3, f_1c) == 0x1c, "R4uObj_002575c0_value3.f_1c");
#endif

struct R4uObj_002575c0_tmp2 {
    u8 pad_0[12];
    GT_PTR32(R4uObj_002575c0_tmp2) f_c;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002575c0_tmp2, f_c) == 0xc, "R4uObj_002575c0_tmp2.f_c");
#endif

struct R4uObj_002575c0_ptr {
    GT_PTR32(R4uVt_002575c0_ptr) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002575c0_ptr, f_0) == 0x0, "R4uObj_002575c0_ptr.f_0");
#endif

struct R4uObj_00257690_object {
    GT_PTR32(void) f_0;
    u8 pad_4[56];
    u32 f_3c;
    u8 f_40;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257690_object, f_0) == 0x0, "R4uObj_00257690_object.f_0");
_Static_assert(offsetof(R4uObj_00257690_object, f_3c) == 0x3c, "R4uObj_00257690_object.f_3c");
_Static_assert(offsetof(R4uObj_00257690_object, f_40) == 0x40, "R4uObj_00257690_object.f_40");
#endif

struct R4uObj_0025770c_object {
    GT_PTR32(void) f_0;
    u8 pad_4[56];
    u32 f_3c;
    u8 f_40;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_0025770c_object, f_0) == 0x0, "R4uObj_0025770c_object.f_0");
_Static_assert(offsetof(R4uObj_0025770c_object, f_3c) == 0x3c, "R4uObj_0025770c_object.f_3c");
_Static_assert(offsetof(R4uObj_0025770c_object, f_40) == 0x40, "R4uObj_0025770c_object.f_40");
#endif

struct R4uObj_00257828_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257828_object, f_0) == 0x0, "R4uObj_00257828_object.f_0");
_Static_assert(offsetof(R4uObj_00257828_object, f_4) == 0x4, "R4uObj_00257828_object.f_4");
_Static_assert(offsetof(R4uObj_00257828_object, f_8) == 0x8, "R4uObj_00257828_object.f_8");
#endif

struct R4uObj_00257860_object {
    GT_PTR32(void) f_0;
    u32 f_4;
    u32 f_8;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257860_object, f_0) == 0x0, "R4uObj_00257860_object.f_0");
_Static_assert(offsetof(R4uObj_00257860_object, f_4) == 0x4, "R4uObj_00257860_object.f_4");
_Static_assert(offsetof(R4uObj_00257860_object, f_8) == 0x8, "R4uObj_00257860_object.f_8");
#endif

struct R4uObj_002578ec_object2 {
    GT_PTR32(R4uVt_002578ec_object2) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_002578ec_object2, f_0) == 0x0, "R4uObj_002578ec_object2.f_0");
#endif

struct R4uObj_00257b5c_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257b5c_object, f_0) == 0x0, "R4uObj_00257b5c_object.f_0");
#endif

struct R4uObj_00257b6c_object {
    GT_PTR32(void) f_0;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257b6c_object, f_0) == 0x0, "R4uObj_00257b6c_object.f_0");
#endif

struct R4uObj_00257d90_ptr {
    u8 pad_0[20];
    GT_PTR32(R4uObj_00257d90_tmp4) f_14;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257d90_ptr, f_14) == 0x14, "R4uObj_00257d90_ptr.f_14");
#endif

struct R4uObj_00257d90_tmp4 {
    u8 pad_0[4];
    GT_PTR32(void) f_4;
};

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R4uObj_00257d90_tmp4, f_4) == 0x4, "R4uObj_00257d90_tmp4.f_4");
#endif

extern s32 r4u_arrs32_004f2ed8[];
extern s32 r4u_arrs32_004f2ee0[];
extern s32 r4u_arrs32_004f2ee4[];
extern s32 r4u_arrs32_004f2ee8[];
extern s32 r4u_arrs32_004f2eec[];
extern s32 r4u_arrs32_004f2ef0[];
extern s32 r4u_arrs32_004f2ef4[];
extern s32 r4u_arrs32_004f2ef8[];
extern s32 r4u_arrs32_004f2efc[];
extern s32 r4u_arrs32_004f2f00[];
extern s32 r4u_arrs32_004f2f04[];
extern s32 r4u_arrs32_004f2f08[];
extern s32 r4u_arrs32_004f2f0c[];
extern s32 r4u_arrs32_004f2f10[];
extern s32 r4u_arrs32_004f2f14[];
extern s32 r4u_arrs32_004f2f18[];
extern s32 r4u_arrs32_004f2f1c[];
extern s32 r4u_arrs32_004f2f20[];
extern s32 r4u_arrs32_004f2f24[];
extern s32 r4u_arrs32_004f2f28[];
extern s32 r4u_arrs32_004f2f2c[];
extern s32 r4u_arrs32_004f2f30[];
extern s32 r4u_arrs32_004f2f34[];
extern s32 r4u_arrs32_004f2f38[];
extern s32 r4u_arrs32_004f2f3c[];
extern s32 r4u_arrs32_004f2f40[];
extern s32 r4u_arrs32_004f2f44[];
extern s32 r4u_arrs32_004f2f48[];
extern s32 r4u_arrs32_004f2f4c[];
extern s32 r4u_arrs32_004f2f50[];
extern s32 r4u_arrs32_004f2f54[];
extern s32 r4u_arrs32_004f2f58[];
extern s32 r4u_arrs32_004f2f5c[];
extern s32 r4u_arrs32_004f2f60[];
extern s32 r4u_arrs32_004f2f64[];
extern s32 r4u_arrs32_004f2f68[];
extern s32 r4u_arrs32_004f2f6c[];
extern s32 r4u_arrs32_004f2f70[];
extern s32 r4u_arrs32_004f2f74[];
extern s32 r4u_arrs32_004f2f78[];
extern s32 r4u_arrs32_004f2f7c[];
extern s32 r4u_arrs32_004f2f80[];
extern s32 r4u_arrs32_004f2f84[];
extern s32 r4u_arrs32_004f2f88[];
extern s32 r4u_arrs32_004f2f8c[];
extern s32 r4u_arrs32_004f2f90[];
extern s32 r4u_arrs32_004f2f94[];
extern s32 r4u_arrs32_004f2f98[];
extern s32 r4u_arrs32_004f2f9c[];
extern s32 r4u_arrs32_004f2fa0[];
extern s32 r4u_arrs32_004f2fa4[];
extern s32 r4u_arrs32_004f2fa8[];
extern s32 r4u_arrs32_004f2fac[];
extern s32 r4u_arrs32_004f2fb0[];
extern s32 r4u_arrs32_004f2fb4[];
extern s32 r4u_arrs32_004f2fb8[];
extern s32 r4u_arrs32_004f2fbc[];
extern s32 r4u_arrs32_004f2fc0[];
extern s32 r4u_arrs32_004f2fc4[];
extern s32 r4u_arrs32_004f2fc8[];
extern s32 r4u_arrs32_004f2fcc[];
extern s32 r4u_arrs32_004f2fd0[];
extern s32 r4u_arrs32_004f2fd4[];
extern s32 r4u_arrs32_004f2fd8[];
extern s32 r4u_arrs32_004f2fdc[];
extern s32 r4u_arrs32_004f2fe0[];
extern s32 r4u_arrs32_004f2fe4[];
extern s32 r4u_arrs32_004f2fe8[];
extern s32 r4u_arrs32_004f2fec[];
extern s32 r4u_arrs32_004f2ff0[];
extern s32 r4u_arrs32_004f2ff4[];
extern s32 r4u_arrs32_004f2ff8[];
extern s32 r4u_arrs32_004f2ffc[];
extern s32 r4u_arrs32_004f3000[];
extern s32 r4u_arrs32_004f3004[];
extern s32 r4u_arrs32_004f3008[];
extern s32 r4u_arrs32_004f300c[];
extern s32 r4u_arrs32_004f3010[];
extern s32 r4u_arrs32_004f3014[];
extern s32 r4u_arrs32_004f3018[];
extern s32 r4u_arrs32_004f301c[];
extern s32 r4u_arrs32_004f3020[];
extern s32 r4u_arrs32_004f3024[];
extern s32 r4u_arrs32_004f3028[];
extern s32 r4u_arrs32_004f302c[];
extern s32 r4u_arrs32_004f3030[];
extern s32 r4u_arrs32_004f3034[];
extern s32 r4u_arrs32_004f3038[];
extern s32 r4u_arrs32_004f303c[];
extern s32 r4u_arrs32_004f3040[];
extern s32 r4u_arrs32_004f3044[];
extern s32 r4u_arrs32_004f3048[];
extern s32 r4u_arrs32_004f304c[];
extern s32 r4u_arrs32_004f3050[];
extern s32 r4u_arrs32_004f3054[];
extern s32 r4u_callee3_0035c804(s32 *object, s32 value2);
extern s32 r4u_callee_0024e824(void *object, u32 value2);
extern s32 r4u_callee_00259444(s32 value);
extern s32 r4u_callee_003274d8(u32 value, u32 value2);
extern s32 r4u_callee_0032a6dc(void);
extern s32 r4u_callee_00331f60(void *object);
extern s32 r4u_callee_0035c804(void *object, s32 value2);
extern s32 r4u_callee_004191ac(s32 value, u32 *object2);
extern s8 r4u_arrs8_004abc54[];
extern s8 r4u_arrs8_004abc5c[];
extern s8 r4u_arrs8_004abc74[];
extern s8 r4u_arrs8_004abcb8[];
extern s8 r4u_arrs8_004abcbc[];
extern s8 r4u_arrs8_004abcc4[];
extern s8 r4u_arrs8_004abccc[];
extern s8 r4u_arrs8_004abcd4[];
extern s8 r4u_arrs8_004abce4[];
extern s8 r4u_arrs8_004abd08[];
extern s8 r4u_arrs8_004abd30[];
extern s8 r4u_arrs8_004abd48[];
extern s8 r4u_arrs8_004abd4c[];
extern s8 r4u_arrs8_004abe78[];
extern s8 r4u_arrs8_004abea0[];
extern s8 r4u_arrs8_004abeac[];
extern s8 r4u_arrs8_004abf88[];
extern s8 r4u_arrs8_004abfa8[];
extern s8 r4u_arrs8_004abfac[];
extern s8 r4u_arrs8_004fb138[];
extern u32 r4u_arru32_004f2db8[];
extern u32 r4u_arru32_004f2dd4[];
extern u32 r4u_arru32_004f2df0[];
extern u32 r4u_arru32_004f2e10[];
extern u32 r4u_arru32_004f2e2c[];
extern u32 r4u_arru32_004f2e4c[];
extern u32 r4u_arru32_004f2e68[];
extern u32 r4u_arru32_004f2e84[];
extern u32 r4u_arru32_004f2ea0[];
extern u32 r4u_arru32_004f2ebc[];
extern u32 r4u_arru32_004f305c[];
extern u32 r4u_arru32_004fb110[];
extern u32 r4u_arru32_004fb124[];
extern u32 r4u_arru32_00570fd0[];
extern u32 r4u_callee2_00252630(u32 value, s32 value2, void *object3);
extern u32 r4u_callee2_00252884(void *object, void *);
extern u32 r4u_callee2_00325e00(u32 value, u8 *object2, s32 value3);
extern u32 r4u_callee3_00252630(void *object, s32 value2, void *object3);
extern u32 r4u_callee3_00252884(u32 value, s32 value2);
extern u32 r4u_callee3_00257c20(u32 value, u32 value2);
extern u32 r4u_callee_0024e7e8(void *object, s32 value2);
extern u32 r4u_callee_00251878(void *object, u32 value2);
extern u32 r4u_callee_00252630(void *object, s32 value2, u32 value3);
extern u32 r4u_callee_002526a8(void *object, void *object2);
extern u32 r4u_callee_00252784(void *object, s32 value2, u32 value3);
extern u32 r4u_callee_00252884(void *object, s32 value2);
extern u32 r4u_callee_00255160(void *object, u32 value2);
extern u32 r4u_callee_00272da8(void *object, void *object2);
extern u32 r4u_callee_00272db0(void *object, void *object2);
extern u32 r4u_callee_00272db8(void *object, void *object2);
extern u32 r4u_callee_00272dc0(void *object, void *object2);
extern u32 r4u_callee_00272dd4(void *object, void *object2);
extern u32 r4u_callee_00272ddc(void *object, void *object2);
extern u32 r4u_callee_00272de4(void *object, void *object2);
extern float r4u_callee_00272df8(void *object, void *object2);
extern u32 r4u_callee_00272e0c(u32 value, void *object2);
extern u32 r4u_callee_00274490(u32 value, void *object2);
extern u32 r4u_callee_00277db0(s32 value);
extern u32 r4u_callee_00325e00(u32 value, u32 value2, s32 value3);
extern u32 r4u_callee_0036041c(s8 *object);
extern u32 r4u_callee_00373b1c(void *object);
extern u32 r4u_data_0024f5a4;
extern u32 r4u_data_0024f814[];
extern u32 r4u_data_0024fc58[];
extern u32 r4u_data_002515f0[];
extern u32 r4u_data_00253894[];
extern u32 r4u_data_00253930[];
extern u32 r4u_data_00253bd4[];
extern u32 r4u_data_00253cb0[];
extern u32 r4u_data_00253d74[];
extern u32 r4u_data_00253e50[];
extern u32 r4u_data_00254c2c[];
extern u32 r4u_data_00255014[];
extern u32 r4u_data_003ead1c;
extern u32 r4u_data_0048a9bc;
extern u32 r4u_data_0048a9c4;
extern u32 r4u_data_0048aa14;
extern u32 r4u_data_0048aa60;
extern u32 r4u_data_0048aa68;
extern u32 r4u_data_004fb124;
extern u32 r4u_data_004fb128;
extern u32 r4u_data_004fb134;
extern u32 r4u_func_00250fa4[];
extern u32 r4u_func_00256828[];
extern u32 r4u_func_00257788[];
extern u32 r4u_func_00257d90[];
extern u64 r4u_callee_00272dc8(void *object, void *object2);
extern u64 r4u_callee_00272dec(void *object, void *object2);
extern u64 r4u_callee_00272e00(void *object, void *object2);
extern GT_PTR32(u8) r4u_tbl_004abcfc[];
extern GT_PTR32(u8) r4u_tbl_004b3440[];
extern GT_PTR32(u8) r4u_tbl_004b35b8[];
extern GT_PTR32(u8) r4u_tbl_004b3730[];
extern GT_PTR32(u8) r4u_tbl_004b4288[];
extern GT_PTR32(u8) r4u_tbl_004b4400[];
extern GT_PTR32(u8) r4u_tbl_004badf8[];
extern GT_PTR32(u8) r4u_tbl_004cdf18[];
extern GT_PTR32(u8) r4u_tbl_004cdf30[];
extern GT_PTR32(u8) r4u_tbl_004cdf48[];
extern GT_PTR32(u8) r4u_tbl_004ce168[];
extern GT_PTR32(u8) r4u_tbl_004ce2b8[];
extern GT_PTR32(u8) r4u_tbl_004ce318[];
extern u8 r4u_arru8_0048a9c8[];
extern u8 r4u_arru8_004ab840[];
extern u8 r4u_arru8_004ab850[];
extern u8 r4u_arru8_004abb80[];
extern u8 r4u_arru8_004f2f14[];
extern u8 r4u_arru8_004f2f24[];
extern u8 r4u_arru8_004f2fe0[];
extern u8 r4u_arru8_004f305c[];
extern u8 r4u_arru8_004fb060[];
extern u8 r4u_arru8_004fb120[];
extern u8 r4u_arru8_004fb124[];
extern u8 r4u_arru8_004fb138[];
extern u8 r4u_arru8_004fb140[];
extern u8 r4u_arru8_00570fd0[];
extern u8 r4u_arru8_00570fdc[];
extern u8 r4u_code_0024f088[];
extern u8 r4u_code_0024f0ac[];
extern u8 r4u_code_0024fea4[];
extern u8 r4u_code_00251154[];
extern u8 r4u_code_00251178[];
extern u8 r4u_code_00251398[];
extern u8 r4u_code_0025186c[];
extern u8 r4u_code_0025188c[];
extern u8 r4u_code_002518b0[];
extern u8 r4u_code_00251c98[];
extern u8 r4u_code_00251ca4[];
extern u8 r4u_code_002521a8[];
extern u8 r4u_code_002521cc[];
extern u8 r4u_code_002542c4[];
extern u8 r4u_code_002548e0[];
extern u8 r4u_code_00254904[];
extern u8 r4u_code_00254de0[];
extern u8 r4u_code_00255174[];
extern u8 r4u_code_00255198[];
extern u8 r4u_code_00255588[];
extern u8 r4u_code_00255594[];
extern u8 r4u_code_00255644[];
extern u8 r4u_code_00255668[];
extern u8 r4u_code_00255a4c[];
extern u8 r4u_code_00255a58[];
extern u8 r4u_code_00255b08[];
extern u8 r4u_code_00255b2c[];
extern u8 r4u_code_00255f14[];
extern u8 r4u_code_00255f20[];
extern u8 r4u_code_00255fd0[];
extern u8 r4u_code_00255ff4[];
extern u8 r4u_code_002563dc[];
extern u8 r4u_code_002563e8[];
extern u8 r4u_code_00256498[];
extern u8 r4u_code_002564bc[];
extern u8 r4u_code_00256b58[];
extern u8 r4u_code_00257c7c[];
extern u8 r4u_str_004ab520[];
extern u8 r4u_str_004ab528[];
extern u8 r4u_str_004ab540[];
extern u8 r4u_str_004ab548[];
extern u8 r4u_str_004ab594[];
extern u8 r4u_str_004ab5a0[];
extern u8 r4u_str_004ab5ac[];
extern u8 r4u_str_004ab5b4[];
extern u8 r4u_str_004ab5e0[];
extern u8 r4u_str_004ab614[];
extern u8 r4u_str_004ab634[];
extern u8 r4u_str_004ab654[];
extern u8 r4u_str_004ab6d8[];
extern u8 r4u_str_004ab6f4[];
extern u8 r4u_str_004ab740[];
extern u8 r4u_str_004ab750[];
extern u8 r4u_str_004ab778[];
extern u8 r4u_str_004ab780[];
extern u8 r4u_str_004ab798[];
extern u8 r4u_str_004ab7a0[];
extern u8 r4u_str_004ab7ec[];
extern u8 r4u_str_004ab810[];
extern u8 r4u_str_004ab81c[];
extern u8 r4u_str_004ab828[];
extern u8 r4u_str_004ab834[];
extern u8 r4u_str_004ab848[];
extern u8 r4u_str_004ab858[];
extern u8 r4u_str_004ab864[];
extern u8 r4u_str_004ab86c[];
extern u8 r4u_str_004ab878[];
extern u8 r4u_str_004ab8d8[];
extern u8 r4u_str_004ab8e4[];
extern u8 r4u_str_004ab918[];
extern u8 r4u_str_004ab934[];
extern u8 r4u_str_004ab980[];
extern u8 r4u_str_004ab990[];
extern u8 r4u_str_004ab9ac[];
extern u8 r4u_str_004ab9f8[];
extern u8 r4u_str_004aba08[];
extern u8 r4u_str_004aba24[];
extern u8 r4u_str_004aba70[];
extern u8 r4u_str_004aba80[];
extern u8 r4u_str_004aba9c[];
extern u8 r4u_str_004abae8[];
extern u8 r4u_str_004abaf0[];
extern u8 r4u_str_004abb04[];
extern u8 r4u_str_004abb0c[];
extern u8 r4u_str_004abb14[];
extern u8 r4u_str_004abb60[];
extern u8 r4u_str_004abb88[];
extern u8 r4u_str_004abbb4[];
extern u8 r4u_str_004abc60[];
extern u8 r4u_str_004abc6c[];
extern u8 r4u_str_004abc7c[];
extern u8 r4u_str_004abc84[];
extern u8 r4u_str_004abc8c[];
extern u8 r4u_str_004abc94[];
extern u8 r4u_str_004abca0[];
extern u8 r4u_str_004abcb0[];
extern u8 r4u_str_004abcdc[];
extern u8 r4u_str_004abce8[];
extern u8 r4u_str_004abcf0[];
extern u8 r4u_str_004abd00[];
extern u8 r4u_str_004abd0c[];
extern u8 r4u_str_004abd14[];
extern u8 r4u_str_004abd24[];
extern u8 r4u_str_004abd38[];
extern u8 r4u_str_004abd40[];
extern u8 r4u_str_004abd50[];
extern u8 r4u_str_004abd5c[];
extern u8 r4u_str_004abd64[];
extern u8 r4u_str_004abd6c[];
extern u8 r4u_str_004abd74[];
extern u8 r4u_str_004abd7c[];
extern u8 r4u_str_004abd88[];
extern u8 r4u_str_004abd90[];
extern u8 r4u_str_004abd98[];
extern u8 r4u_str_004abda0[];
extern u8 r4u_str_004abdac[];
extern u8 r4u_str_004abdb4[];
extern u8 r4u_str_004abdc0[];
extern u8 r4u_str_004abdc8[];
extern u8 r4u_str_004abdd0[];
extern u8 r4u_str_004abdd8[];
extern u8 r4u_str_004abde0[];
extern u8 r4u_str_004abde8[];
extern u8 r4u_str_004abdf0[];
extern u8 r4u_str_004abe00[];
extern u8 r4u_str_004abe10[];
extern u8 r4u_str_004abe18[];
extern u8 r4u_str_004abe28[];
extern u8 r4u_str_004abe38[];
extern u8 r4u_str_004abe44[];
extern u8 r4u_str_004abe4c[];
extern u8 r4u_str_004abe58[];
extern u8 r4u_str_004abe64[];
extern u8 r4u_str_004abe6c[];
extern u8 r4u_str_004abe7c[];
extern u8 r4u_str_004abe84[];
extern u8 r4u_str_004abe90[];
extern u8 r4u_str_004abe98[];
extern u8 r4u_str_004abea4[];
extern u8 r4u_str_004abeb4[];
extern u8 r4u_str_004abebc[];
extern u8 r4u_str_004abec4[];
extern u8 r4u_str_004abecc[];
extern u8 r4u_str_004abed4[];
extern u8 r4u_str_004abee0[];
extern u8 r4u_str_004abef0[];
extern u8 r4u_str_004abefc[];
extern u8 r4u_str_004abf0c[];
extern u8 r4u_str_004abf18[];
extern u8 r4u_str_004abf24[];
extern u8 r4u_str_004abf30[];
extern u8 r4u_str_004abf3c[];
extern u8 r4u_str_004abf44[];
extern u8 r4u_str_004abf54[];
extern u8 r4u_str_004abf64[];
extern u8 r4u_str_004abf70[];
extern u8 r4u_str_004abf80[];
extern u8 r4u_str_004abf8c[];
extern u8 r4u_str_004abf94[];
extern u8 r4u_str_004abf9c[];
extern u8 r4u_str_004abfb4[];
extern u8 r4u_str_004abfbc[];
extern u8 r4u_u8_004fb138;
extern void * r4u_callee2_00257c20(void *object, u32 value2);
extern void * r4u_callee2_0035c804(void *object, s32 value2);
extern void * r4u_callee2_004191ac(s32 value, u32 *object2);
extern void * r4u_callee_0024e61c(void);
extern void * r4u_callee_00257c20(u32 value, u32 value2);
extern void * r4u_callee_00257c88(void);
extern void * r4u_callee_00272a94(void);
extern void * r4u_callee_00272f20(s32 *object, s32 value2);
extern void * r4u_callee_0035b100(void *object);
extern void * r4u_callee_0035b444(void *object, void *object2);
extern void * r4u_callee_0035e344(s32 value);
extern void * r4u_callee_00419250(void *object, u32 *object2);
extern void * r4u_callee_00419288(void *object, u32 *object2);
extern void * r4u_callee_00419530(void *object, void *object2, void *object3);
extern void * r4u_callee_0041acc0(void *object, void *object2);
extern GT_PTR32(void) r4u_ptr_0048a9b8;
extern GT_PTR32(void) r4u_ptr_0048a9c0;
extern GT_PTR32(void) r4u_ptr_0048aa10;
extern GT_PTR32(void) r4u_ptr_0048aa5c;
extern GT_PTR32(void) r4u_ptr_0048aa64;
extern GT_PTR32(void) r4u_ptr_004db7c4;
extern GT_PTR32(void) r4u_ptr_004db7cc;
extern GT_PTR32(void) r4u_ptr_004fb12c;
extern GT_PTR32(void) r4u_ptr_004fb130;
extern GT_PTR32(void) r4u_ptr_004fbaac;
extern void r4u_callee2_0024e660(void *object, void *object2);
extern void r4u_callee2_0024f34c(void *object, void *source_slot);
extern void r4u_callee2_002525c0(s32 value, void *object2, u32 value3);
extern void r4u_callee2_0025270c(s32 value, u32 value2, void *object3);
extern void r4u_callee2_00252824(void *object, void *object2);
extern void r4u_callee2_00252974(s32 value);
extern void r4u_callee2_00253854(void *object, u32 value2);
extern void r4u_callee2_00253b54(void *object, void *object2, void *object3, u32 value4);
extern void r4u_callee2_002566e4(void *object, u32 value2);
extern u32 r4u_callee2_002579ec(s32 *object);
extern void r4u_callee2_00257a28(void *object);
extern void r4u_callee2_00257a78(void *object, u32 value2);
extern u32 r4u_callee2_00257ab8(s32 *object, void *object2);
extern void r4u_callee2_00257ad8(s32 *object, s32 value2);
extern void r4u_callee2_00257b7c(void *object, u32 value2);
extern void r4u_callee2_0026572c(void *object, s32 *object2);
extern void r4u_callee2_00265b3c(s32 *object, s8 *object2);
extern void r4u_callee2_00265d68(s32 *object);
extern void r4u_callee2_00272aa0(void);
extern void r4u_callee2_00375a88(u32 *object, u32 *object2, u32 value3);
extern void r4u_callee2_00381eb8(void *object, s32 value2, void *object3);
extern u32 r4u_callee2_0038450c(void *object, void *object2, void *object3);
extern u32 r4u_callee2_00386004(void *object, void *object2, void *object3);
extern void r4u_callee3_002525c0(s32 value, void *object2, void *object3);
extern void r4u_callee3_0025270c(void *object, u32 value2, void *object3);
extern void r4u_callee3_00252824(s32 value, void *object2);
extern void r4u_callee3_00257a78(void *object, s32 *object2);
extern void r4u_callee3_00257ab8(void *object, s32 *object2);
extern void r4u_callee3_00257ad8(s32 *object, void *object2);
extern void r4u_callee3_00265b3c(s32 *object, void *object2);
extern void r4u_callee3_00272aa0(u32 value, void *object2);
extern void r4u_callee3_00375a88(u32 value, u32 *object2, u32 value3);
extern void r4u_callee3_00381eb8(u32 *object, s32 value2, void *object3);
extern void r4u_callee4_00257a78(void *object, void *object2);
extern void r4u_callee_0024e660(void *object, void *);
extern void r4u_callee_0024ea18(void *object, void *object2);
extern void r4u_callee_0024f34c(void *object, u32 value2);
extern void r4u_callee_0024f5a4(s32 value, void *object2, void *object3, s32 value4, u32 value5);
extern void r4u_callee_00250f3c(u32 *object, void *object2, u32 value3);
extern void r4u_callee_00251d70(u32 value, u32 value2);
extern void r4u_callee_00251e14(void *object, void *object2);
extern void r4u_callee_00252018(u32 *object, s32 value2, s32 value3, u32 value4, u32 value5);
extern void r4u_callee_002525c0(s32 value, u32 value2, u32 value3);
extern u32 r4u_callee_0025270c(void *, u32, u32);
extern void r4u_callee_00252824(s32 value, u32 value2);
extern void r4u_callee_00252974(void *object);
extern void r4u_callee_00253714(u32 *object, u32 value2, u32 value3, u32 value4);
extern void r4u_callee_00253854(void *object, void *);
extern void r4u_callee_00253b54(void *object, void *object2, void *object3, void *object4);
extern void r4u_callee_00254394(u32 *object, u32 *object2);
extern void r4u_callee_00254928(s32 value, void *object2);
extern void r4u_callee_00254b38(void *object, u32 value2);
extern void r4u_callee_002566e4(void *object, void *);
extern void r4u_callee_0025770c(u32 *object, void *object2, u32 value3);
extern void r4u_callee_00257828(void *object);
extern void r4u_callee_00257930(s32 *object);
extern void r4u_callee_00257970(s32 *object);
extern u32 r4u_callee_002579ec(void *object);
extern void r4u_callee_00257a08(void *object);
extern void r4u_callee_00257a28(s32 value);
extern void r4u_callee_00257a78(s32 *object, void *object2);
extern void r4u_callee_00257ab8(void *object, void *object2);
extern void r4u_callee_00257ad8(void *object, s32 value2);
extern void r4u_callee_00257b7c(void *object);
extern void r4u_callee_0026572c(void *object, void *object2);
extern void r4u_callee_00265b3c(void *object, void *object2);
extern void r4u_callee_00265d68(void *object);
extern void r4u_callee_002692d4(void *object, void *object2);
extern void r4u_callee_0026f34c(void *object, s16);
extern void r4u_callee_00272aa0(void *object);
extern void r4u_callee_00272acc(void *source_object);
extern void r4u_callee_00272e3c(void *object, u32 value2, u32 value3, u32, u32, u32, float, float);
extern void r4u_callee_00273c54(u32 value, void *object2, void *object3, u32 value4, u32 value5);
extern void r4u_callee_00273ff8(void *object);
extern u32 r4u_callee_002740b0(void *object);
extern u32 r4u_callee_002794e4(void *object);
extern u32 r4u_callee_002795fc(s32 value, u8 *object2, void *object3);
extern void r4u_callee_0027f160(void *object, u64 value2);
extern void r4u_callee_002811cc(u32 value, u32 value2);
extern void r4u_callee_00281b1c(void *object, u32 value2);
extern void r4u_callee_00283eec(void *out_slot, float value);
extern void r4u_callee_0028e114(u32 *object, void *object2, u32 value3, void *object4, void *object5, void *object6);
extern void r4u_callee_0028e548(void *object, u32 value2);
extern void r4u_callee_002910d0(void *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee_002920c0(void *object, s8 value2);
extern void r4u_callee_002a9510(void *object);
extern void r4u_callee_002a95f0(void *object);
extern void r4u_callee_002a9860(void *object);
extern void r4u_callee_002a99c4(u32 *object);
extern void r4u_callee_00317858(u32 *object, u32 value2, u32 value3);
extern void r4u_callee_003304b0(void *object);
extern void r4u_callee_003304e0(void *object);
extern u32 r4u_callee_0033057c(void *object);
extern void r4u_callee_00331254(void *object, u32 value2, u32 value3);
extern void r4u_callee_00333640(void *object, void *object2, ...);
extern void r4u_callee_00360494(u8 *object);
extern void r4u_callee_00360654(void *object);
extern void r4u_callee_00375a88(u32 *object, void *object2, u32 value3);
extern void r4u_callee_0038142c(void *object, void *object2);
extern void r4u_callee_003815e0(void *object, s32 *object2);
extern void r4u_callee_00381eb8(void *object, void *object2, void *object3);
extern void r4u_callee_00383108(void *object, void *object2, u32 value3);
extern void r4u_callee_003838e8(void *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee_0038450c(void *object, void *object2, u32 value3);
extern u32 r4u_callee_00386004(void *object, void *object2, u32 value3);
extern void r4u_callee_0038951c(void *object, void *object2, u32 value3, u32 value4);
extern void r4u_callee_003ead1c(void *object, u8 *object2, u32 value3);
extern void r4u_callee_003f9550(void *object, void *object2, u32 value3);
extern void r4u_callee_004193ac(void *object, void *object2, void *object3);
extern void r4u_callee_004193f0(void *object, void *object2, void *object3, void *object4);
extern void r4u_callee_00419728(void *object, s32 value2);
extern void r4u_callee_004197a4(u32 value, void *object2, void *object3);
extern void r4u_callee_00419a0c(void *object, void *object2, void *object3);
extern void r4u_callee_00419a98(void *object, void *object2, void *object3, void *object4);
extern u32 r4u_callee_00419cac(void *object, void *object2, void *object3, void *object4);
extern void r4u_callee_0041a370(void *object, void *object2, void *object3);
extern u32 r4u_callee_0041aac0(void *object, void *object2, void *object3, void *object4);
extern void r4u_callee_0041ac60(void *object, s32 value2);

R4uObj_0024f3cc_ptr *r4u_st_0024f3cc(R4uObj_0024f3cc_value *value, u32 value2);
R4uObj_0024f45c_tmp *fn_str_stmember_0024f45c(R4uObj_0024f45c_value *value);
R4uObj_002540a4_tmp2 *r4u_st_002540a4(R4uObj_002540a4_object *object, u32 value2);
R4uObj_00256764_ptr *r4u_st_00256764(u32 value, u32 value2);
s32 r4u_st_00254564(R4uObj_00254564_value *value, void *value2);
s32 r4u_st_00254634(R4uObj_00254634_value *value, void *value2);
s32 r4u_st_00254bb8(R4uObj_00254bb8_value *value);
u32 *fn_str_stmember_00250830(u32 *object, s32 value2, R4uObj_00250830_value3 *value3, void *value4);
u32 *r4u_st_00257b2c(u32 *object, u32 *object2);
u32 fn_str_stmember_0024f9ac(R4uObj_0024f9ac_value *value, u32 value2);
u32 fn_str_strecord_002573f0(u32 value, R4uObj_002573f0_value2 *value2, R4uObj_002573f0_value3 *value3, s32 value4);
u32 r4u_st_0025229c(R4uObj_0025229c_value *value);
u32 r4u_st_002522f0(u32 value, R4uObj_002522f0_value2 *value2);
u32 r4u_st_00252358(R4uObj_00252358_value *value);
u32 r4u_st_002523e8(u32 value, R4uObj_002523e8_value2 *value2);
u32 r4u_st_00252450(u32 value, R4uObj_00252450_value2 *value2);
u32 r4u_st_00252504(u32 value, R4uObj_00252504_value2 *value2, u32 value3);
u32 r4u_st_00252630(u32 value, R4uObj_00252630_value2 *value2, u32 value3);
u32 r4u_st_00252784(u32 value, R4uObj_00252784_value2 *value2, u32 value3);
u32 r4u_st_00252884(u32 value, R4uObj_00252884_value2 *value2);
u32 r4u_st_00252a24(u32 value, R4uObj_00252a24_object2 *object2, u32 value3, u32 value4);
u32 r4u_st_00252bd4(u32 value, R4uObj_00252bd4_object2 *object2, R4uObj_00252bd4_object3 *object3);
u32 r4u_st_00252e8c(u32 value, u32 value2, R4uObj_00252e8c_object3 *object3);
u32 r4u_st_00252f80(u32 value, R4uObj_00252f80_value2 *value2, R4uObj_00252f80_object3 *object3);
u32 r4u_st_00253034(R4uObj_00253034_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8);
u32 r4u_st_002530c0(R4uObj_002530c0_object *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7);
u32 r4u_st_0025314c(R4uObj_0025314c_object *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7);
u32 r4u_st_002531d8(R4uObj_002531d8_object *object, u32 value2, u32 value3, u32 value4, float fvalue5);
u32 r4u_st_00253304(R4uObj_00253304_object *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6);
u32 r4u_st_00253390(R4uObj_00253390_object *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6);
u32 r4u_st_0025341c(R4uObj_0025341c_object *object, u32 value2, u32 value3, float fvalue4);
float r4u_st_00253548(R4uObj_00253548_object *object, u32 value2, u32 value3, u32 value4);
u32 r4u_st_0025367c(u32 value, R4uObj_0025367c_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8);
u32 r4u_st_00254518(R4uObj_00254518_value *value);
u64 r4u_st_00253264(R4uObj_00253264_object *object, u32 value2, u32 value3, u32 value4, u32 value5);
u64 r4u_st_002534a8(R4uObj_002534a8_object *object, u32 value2, u32 value3, u32 value4);
u64 r4u_st_002535dc(R4uObj_002535dc_object *object, u32 value2, u32 value3, u32 value4);
u8 *fn_str_stmember_00250a58(u8 *object, s32 value2, R4uObj_00250a58_value3 *value3, void *value4);
u8 *r4u_st_00257c88(void);
u32 r4u_st_0024f56c(s32 value, u32 value2, void *value3);
u32 r4u_st_00251984(void *value, R4uObj_00251984_object2 *object2);
u32 r4u_st_00252ddc(R4uObj_00252ddc_value *value, R4uObj_00252ddc_object2 *object2);
u32 r4u_st_0025526c(void *value, R4uObj_0025526c_object2 *object2);
u32 r4u_st_00257be0(void);
void *r4u_st_0024f1c0(void *value, u32 value2, u32 value3);
void *r4u_st_00251420(void *value, R4uObj_00251420_value2 *value2, R4uObj_00251420_value3 *value3);
void *r4u_st_00251690(void *value, R4uObj_00251690_value2 *value2, R4uObj_00251690_value3 *value3);
void *r4u_st_00251ad0(void *value, u32 value2, R4uObj_00251ad0_value3 *value3);
void *r4u_st_002549d0(void *value, u32 value2, u32 value3);
void *r4u_st_002553b8(void *value, u32 value2, R4uObj_002553b8_value3 *value3);
void *r4u_st_00255d4c(void *value, u32 value2, R4uObj_00255d4c_value3 *value3);
void *r4u_st_00256214(void *value, u32 value2, R4uObj_00256214_value3 *value3);
void *r4u_st_002564c8(R4uObj_002564c8_value *value);
void *r4u_st_002567d4(void *value, u32 value2, u32 value3);
void *r4u_st_002575c0(void *value, R4uObj_002575c0_value2 *value2, R4uObj_002575c0_value3 *value3, s32 value4);
void *r4u_st_002578ec(void *value, R4uObj_002578ec_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8);
u32 fn_str_archive_byte_data_00256a18(R4uObj_00256a18_object *object);
void fn_str_file_00257e8c(s32 value, s32 value2);
void fn_str_stmember_0024f5a4(R4uObj_0024f5a4_value *value, u32 *object2, void *value3, s32 value4, u32 value5);
void fn_str_stmember_0024feb0(R4uObj_0024feb0_value *value, u32 *object2);
void fn_str_stmember_00250718(R4uObj_00250718_value *value, R4uObj_00250718_value2 *value2);
void fn_str_stmember_00250958(s32 value, R4uObj_00250958_value2 *value2, void *value3, u32 value4);
void fn_str_stobject_00254974(s32 value, s32 value2);
void fn_str_stobject_00254c2c(u32 value, u32 value2, s32 value3, u32 value4);
u32 fn_str_stobject_00254ce8(R4uObj_00254ce8_object *object);
u32 fn_str_stobject_00255014(u32 *object);
u32 fn_str_strecord_00251da0(u32 value, u32 value2, u32 value3);
u32 fn_str_strecord_00251e94(u32 value, u32 *object2, u32 value3);
void fn_str_strecord_002521e0(s32 value, s32 value2);
void fn_str_strecord_00253894(u32 value, u32 value2, s32 value3, R4uObj_00253894_object4 *object4);
void fn_str_strecord_00253930(u32 value, u32 value2, s32 value3, R4uObj_00253930_object4 *object4);
void fn_str_strecord_00253bd4(u32 *object, u32 value2, s32 value3, R4uObj_00253bd4_object4 *object4);
void fn_str_strecord_00253cb0(u32 *object, u32 value2, s32 value3, R4uObj_00253cb0_object4 *object4);
void fn_str_strecord_00253d74(u32 *object, u32 value2, s32 value3, u32 value4);
u32 fn_str_strecord_00253e50(u32 *object, void *object2);
void fn_str_strecord_00254118(R4uObj_00254118_object *object);
void fn_str_strecord_00256b64(R4uObj_00256b64_value *value, R4uObj_00256b64_value2 *value2, R4uObj_00256b64_object3 *object3);
void fn_str_strecord_00257070(R4uObj_00257070_value *value, R4uObj_00257070_object2 *object2, R4uObj_00257070_object3 *object3);
void fn_str_strecord_002572d0(R4uObj_002572d0_value *value, R4uObj_002572d0_value2 *value2);
u32 fn_str_strecord_002574d8(R4uObj_002574d8_value *value, R4uObj_002574d8_value2 *value2, s32 value3, u32 value4);
void fn_str_ststring_00251184(s32 value, s32 value2);
u32 fn_str_ststring_002515f0(u32 *object);
u32 fn_str_ststring_00251774(R4uObj_00251774_object *object);
void fn_str_ststructure_0024f0d8(s32 value, s32 value2);
void fn_str_ststructure_0024f814(u32 value, u32 value2, s32 value3, R4uObj_0024f814_object4 *object4);
void fn_str_ststructure_0024fc58(u32 value, u32 value2, s32 value3, R4uObj_0024fc58_object4 *object4);
u32 fn_str_ststructure_0024fd4c(R4uObj_0024fd4c_object *object);
u32 r4u_st_0024f134(s32 value, u8 *object2, void *value3);
void r4u_st_00250ed4(R4uObj_00250ed4_object *object, u32 value2, u32 value3);
void r4u_st_00250f3c(R4uObj_00250f3c_object *object, u32 value2, u32 value3);
void r4u_st_00250fa4(u32 *object);
u32 r4u_st_00251058(R4uObj_00251058_object *object);
u32 r4u_st_002510a0(R4uObj_002510a0_object *object);
void r4u_st_002510e8(R4uObj_002510e8_object *object);
void r4u_st_002518bc(s32 value, s32 value2);
void r4u_st_00251b48(u32 value, R4uObj_00251b48_value2 *value2, GT_PTR32(R4uObj_00251b48_object3) *object3);
u32 r4u_st_00251bb8(R4uObj_00251bb8_object *object);
void r4u_st_00251f30(void *value, u32 value2);
u32 r4u_st_002524c0(R4uObj_002524c0_value *value);
u32 r4u_st_0025257c(R4uObj_0025257c_value *value);
void r4u_st_002525c0(R4uObj_002525c0_value *value, u32 value2, u32 value3);
u32 r4u_st_002526a8(R4uObj_002526a8_value *value, u32 value2);
u32 r4u_st_0025270c(R4uObj_0025270c_value *value, u32 value2, u32 value3);
u32 r4u_st_0025277c(void *object1, u32 value2, u32 value3);
void r4u_st_00252824(R4uObj_00252824_value *value, u32 value2);
void r4u_st_002528ec(R4uObj_002528ec_value *value, s32 *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8);
void r4u_st_00252974(R4uObj_00252974_value *value);
void r4u_st_00252cd8(R4uObj_00252cd8_object *object, R4uObj_00252cd8_object2 *object2, u32 value3);
void r4u_st_00252f08(u32 value, R4uObj_00252f08_object2 *object2, u32 value3);
void r4u_st_00253714(R4uObj_00253714_object *object, void *value2, void *value3, u32 value4);
void r4u_st_00253784(R4uObj_00253784_object *object, void *value2, void *value3, u32 value4);
void r4u_st_002539fc(R4uObj_002539fc_value *value);
u32 r4u_st_00253ad4(void *value, u32 value2, u32 value3, u32 value4);
void r4u_st_00253b54(void *value, u32 value2, u32 value3, u32 value4);
u32 r4u_st_00253fd4(R4uObj_00253fd4_object *object);
u32 r4u_st_00254014(R4uObj_00254014_object *object);
void r4u_st_00254054(R4uObj_00254054_object *object);
void r4u_st_00254394(R4uObj_00254394_object *object, R4uObj_00254394_object2 *object2);
u32 r4u_st_00254458(void *value, void *value2);
u32 r4u_st_002544b8(void *value, void *value2);
void r4u_st_00254794(R4uObj_00254794_value *value, u32 value2, void *value3, s32 value4);
void r4u_st_00254910(u32 value, void *value2);
void r4u_st_00254928(R4uObj_00254928_value *value, u32 value2);
void r4u_st_00254e68(u32 value, R4uObj_00254e68_value2 *value2, R4uObj_00254e68_object3 *object3);
void r4u_st_00254fc8(u32 value, R4uObj_00254fc8_value2 *value2);
void r4u_st_002551a4(s32 value, s32 value2);
void r4u_st_00255434(u32 value, R4uObj_00255434_value2 *value2, GT_PTR32(R4uObj_00255434_object3) *object3);
u32 r4u_st_002554a8(R4uObj_002554a8_object *object);
void r4u_st_00255674(s32 value, s32 value2);
void r4u_st_002558fc(u32 value, R4uObj_002558fc_value2 *value2, GT_PTR32(R4uObj_002558fc_object3) *object3);
u32 r4u_st_0025596c(R4uObj_0025596c_object *object);
void r4u_st_00255b38(s32 value, s32 value2);
void r4u_st_00255dc4(u32 value, R4uObj_00255dc4_value2 *value2, GT_PTR32(R4uObj_00255dc4_object3) *object3);
u32 r4u_st_00255e34(R4uObj_00255e34_object *object);
void r4u_st_00256000(s32 value, s32 value2);
void r4u_st_0025628c(u32 value, R4uObj_0025628c_value2 *value2, GT_PTR32(R4uObj_0025628c_object3) *object3);
u32 r4u_st_002562fc(R4uObj_002562fc_object *object);
void r4u_st_002564e8(s32 value, s32 value2);
s32 r4u_st_00256544(R4uObj_00256544_value *value, u32 value2);
void r4u_st_00256828(u32 value, u32 value2, s32 value3, R4uObj_00256828_value4 *value4);
void r4u_st_00256924(R4uObj_00256924_value *value, u32 *object2);
void r4u_st_00257690(R4uObj_00257690_object *object, void *value2, u32 value3);
void r4u_st_0025770c(R4uObj_0025770c_object *object, void *value2, u32 value3);
u32 r4u_st_00257788(u32 *object);
void r4u_st_00257828(R4uObj_00257828_object *object);
void r4u_st_00257860(R4uObj_00257860_object *object);
void r4u_st_00257b5c(R4uObj_00257b5c_object *object);
void r4u_st_00257b6c(R4uObj_00257b6c_object *object);
s32 r4u_st_00257c20(u32 value, u32 value2);
u32 r4u_st_00257d90(void);

#endif
