/* GT PSP EBOOT 0x002aae04 - dump an MDeclValue's module tree into an MDumpModule. */
#include "r5u_b12.h"

void *r5u_b12_002aae04(void *out_slot, R5uB12MDecl_002aae04 *decl, R5uB12ListHead_002aae04 *head)
{
  R5uB12TreeNode_002aae04 *tree_node;
  R5uB12Key_002aae04 *key;
  R5uB12Entry_002aae04 *entry;
  R5uB12Entry_002aae04 temp_entry;
  R5uB12DumpModule_002aae04 *module;
  R5uB12DumpValue_002aae04 *value;
  R5uB12ListNode_002aae04 *list_node;
  R5uB12Obj_002aae04 *object;
  u8 *vec_begin;
  u8 *vec_end;
  u8 *name;
  u8 *str_slot GT_SLOT_INIT;
  u8 scratch[3];
  u8 alloc_tmp[4];
  void *temp_slot GT_SLOT_INIT;
  void *slot64 GT_SLOT_INIT;
  void *slot60 GT_SLOT_INIT;
  void *slot5c GT_SLOT_INIT;
  void *slot58 GT_SLOT_INIT;
  void *slot68 GT_SLOT_INIT;
  void *slot80 GT_SLOT_INIT;
  void *slot7c GT_SLOT_INIT;
  void *node_ptr GT_SLOT_INIT;
  void *raw_decl GT_SLOT_INIT;
  void *extracted;
  void *tree_end;
  void *dump_obj;
  void *dump_end;
  u32 count;
  u32 index;
  u32 offset;
  s32 depth_count;
  s32 depth;

  r5u_b12_callee_00257ab8(out_slot, r5u_b12_data_004f2ed8);
  temp_slot = 0;
  slot64 = 0;
  slot60 = 0;
  slot5c = 0;
  slot58 = 0;
  slot68 = 0;
  slot80 = 0;
  slot7c = 0;
  node_ptr = 0;
  raw_decl = 0;
  extracted = 0;
  str_slot = 0;
  if (decl->f_14 != 7)
  {
    if (decl->f_38 == 0)
    {
      raw_decl = decl;
      r5u_b12_callee_002aa20c(&temp_slot, &raw_decl);
      module = (R5uB12DumpModule_002aae04 *)r5u_b12_callee_00257c20(0x20, 4);
      r5u_b12_callee_00257828(module);
      GT_STORE_P(module->f_0 , r5u_b12_data_004d1e30);
      r5u_b12_callee_002aa214(&module->f_c, &temp_slot);
      GT_STORE_P(module->f_0 , r5u_b12_data_004d1e80);
      module->f_10 = 0;
      GT_STORE_P(module->f_14 , 0);
      GT_STORE_P(module->f_1c , 0);
      GT_STORE_P(module->f_18 , 0);
      node_ptr = module;
      r5u_b12_callee_002b2f54(&slot68, &node_ptr);
      if (out_slot != (void *)&slot68)
      {
        r5u_b12_callee_00257ad8(out_slot, slot68);
      }
      r5u_b12_callee_002579ec(&slot68);
      r5u_b12_callee_002579ec(&temp_slot);
    }
    else
    {
      vec_begin = GT_LOAD_P(u8, decl->f_3c);
      if (vec_begin == GT_LOAD_P(u8, decl->f_40))
      {
        tree_node = (R5uB12TreeNode_002aae04 *)GT_LOAD_P(void, decl->f_30);
        tree_end = (void *)&decl->f_28;
        if ((void *)tree_node != tree_end)
        {
          do
          {
            key = GT_LOAD_P(R5uB12Key_002aae04, tree_node->f_10);
            name = GT_LOAD_P(u8, key->f_4);
            r5u_b12_callee_002aa214(&temp_slot, &tree_node->f_14);
            vec_end = GT_LOAD_P(u8, decl->f_40);
            GT_STORE_P(temp_entry.f_0 , name);
            GT_STORE_P(temp_entry.f_4 , temp_slot);
            temp_entry.f_8 = 0;
            if (vec_end == GT_LOAD_P(u8, decl->f_44))
            {
              r5u_b12_callee_004316c8(&decl->f_3c, GT_LOAD_P(u8, decl->f_40), &temp_entry);
            }
            else
            {
              entry = (R5uB12Entry_002aae04 *)(void *)vec_end;
              vec_end = 0;
              if (entry != 0)
              {
                GT_STORE_P(entry->f_0 , name);
                r5u_b12_callee_002aa214(&entry->f_4, &temp_slot);
                entry->f_8 = temp_entry.f_8;
                vec_end = GT_LOAD_P(u8, decl->f_40);
              }
              GT_STORE_P(decl->f_40 , vec_end + 0xc);
            }
            r5u_b12_callee_002579ec(&temp_slot);
            tree_node = (R5uB12TreeNode_002aae04 *)r5u_b12_callee_0035b100(tree_node);
          } while ((void *)tree_node != tree_end);
        }
        if (GT_LOAD_P(u8, decl->f_3c) != GT_LOAD_P(u8, decl->f_40))
        {
          count = (u32)((GT_LOAD_P(u8, decl->f_40) - GT_LOAD_P(u8, decl->f_3c)) / 12);
          depth_count = (s32)count;
          depth = 0;
          if (depth_count != 1)
          {
            do
            {
              depth_count >>= 1;
              depth = depth + 1;
            } while (depth_count != 1);
            depth = depth * 2;
          }
          r5u_b12_callee_004326e8(GT_LOAD_P(u8, decl->f_3c), GT_LOAD_P(u8, decl->f_40), depth, GT_LOAD_P(u8, decl->f_3c));
          r5u_b12_callee_00431c80(GT_LOAD_P(u8, decl->f_3c), GT_LOAD_P(u8, decl->f_40), GT_LOAD_P(u8, decl->f_3c));
        }
      }
      raw_decl = decl;
      r5u_b12_callee_002aa20c(&temp_slot, &raw_decl);
      module = (R5uB12DumpModule_002aae04 *)r5u_b12_callee_00257c20(0x20, 4);
      r5u_b12_callee_00257828(module);
      GT_STORE_P(module->f_0 , r5u_b12_data_004d1e30);
      r5u_b12_callee_002aa214(&module->f_c, &temp_slot);
      GT_STORE_P(module->f_0 , r5u_b12_data_004d1e80);
      module->f_10 = 0;
      GT_STORE_P(module->f_14 , 0);
      GT_STORE_P(module->f_1c , 0);
      GT_STORE_P(module->f_18 , 0);
      node_ptr = module;
      r5u_b12_callee_002b2f54(&slot64, &node_ptr);
      r5u_b12_callee_002579ec(&temp_slot);
      count = (u32)((GT_LOAD_P(u8, decl->f_40) - GT_LOAD_P(u8, decl->f_3c)) / 12);
      offset = 0;
      for (index = 0; index < count; index = index + 1)
      {
        entry = (R5uB12Entry_002aae04 *)(void *)(GT_LOAD_P(u8, decl->f_3c) + offset);
        if (entry->f_8 == 0)
        {
          entry->f_8 = 1;
          object = (R5uB12Obj_002aae04 *)GT_LOAD_P(void, entry->f_4);
          if (object == 0)
          {
            r5u_b12_callee_00257b7c(r5u_b12_str_004af9cc);
          }
          r5u_b12_callee_002aa358(&slot7c, object);
          extracted = slot7c;
          r5u_b12_callee_002579ec(&slot7c);
          if (extracted == (void *)decl)
          {
            object = (R5uB12Obj_002aae04 *)GT_LOAD_P(void, entry->f_4);
            if (object == 0)
            {
              r5u_b12_callee_00257b7c(r5u_b12_str_004af9cc);
            }
            GT_LOAD_FN(GtFn_R5uB12Vt_002aae04_f_20, GT_LOAD_P(R5uB12Vt_002aae04, object->f_0)->f_20)(&slot60, object, head);
            dump_obj = slot64;
            if (slot60 != 0)
            {
              if (slot64 == 0)
              {
                r5u_b12_callee_00257b7c(r5u_b12_str_004af9d8);
              }
              r5u_b12_callee_002b30ec(dump_obj, &slot60);
            }
          }
          else
          {
            if (slot64 == 0)
            {
              r5u_b12_callee_00257b7c(r5u_b12_str_004af9d8);
              dump_end = 0;
            }
            else
            {
              module = (R5uB12DumpModule_002aae04 *)slot64;
              dump_end = GT_LOAD_P(void, module->f_18);
            }
            if (slot64 != 0 && GT_LOAD_P(void, ((R5uB12DumpModule_002aae04 *)slot64)->f_14) != dump_end)
            {
              list_node = (R5uB12ListNode_002aae04 *)r5u_b12_callee_00257c20(0xc, 4);
              if (list_node != 0)
              {
                r5u_b12_callee_002b2f6c(&list_node->f_8, &slot64);
              }
              r5u_b12_callee_00358078(list_node, head);
            }
            object = (R5uB12Obj_002aae04 *)GT_LOAD_P(void, entry->f_4);
            if (object == 0)
            {
              r5u_b12_callee_00257b7c(r5u_b12_str_004af9cc);
            }
            r5u_b12_callee_002aa358(&slot60, object);
            object = (R5uB12Obj_002aae04 *)slot60;
            if (object == 0)
            {
              r5u_b12_callee_00257b7c(r5u_b12_str_004af9a4);
            }
            GT_LOAD_FN(GtFn_R5uB12Vt_002aae04_f_20, GT_LOAD_P(R5uB12Vt_002aae04, object->f_0)->f_20)(&slot5c, object, head);
            if (slot5c != 0)
            {
              list_node = (R5uB12ListNode_002aae04 *)r5u_b12_callee_00257c20(0xc, 4);
              if (list_node != 0)
              {
                r5u_b12_callee_002b2f6c(&list_node->f_8, &slot5c);
              }
              r5u_b12_callee_00358078(list_node, head);
            }
            if (GT_LOAD_P(void, head->f_0) == (void *)head)
            {
              vec_begin = GT_LOAD_P(u8, decl->f_3c);
            }
            else
            {
              list_node = (R5uB12ListNode_002aae04 *)GT_LOAD_P(void, head->f_4);
              if (GT_LOAD_P(void, list_node->f_8) != slot64)
              {
                raw_decl = decl;
                r5u_b12_callee_002aa20c(&temp_slot, &raw_decl);
                module = (R5uB12DumpModule_002aae04 *)r5u_b12_callee_00257c20(0x20, 4);
                r5u_b12_callee_00257828(module);
                GT_STORE_P(module->f_0 , r5u_b12_data_004d1e30);
                r5u_b12_callee_002aa214(&module->f_c, &temp_slot);
                GT_STORE_P(module->f_0 , r5u_b12_data_004d1e80);
                module->f_10 = 0;
                GT_STORE_P(module->f_14 , 0);
                GT_STORE_P(module->f_1c , 0);
                GT_STORE_P(module->f_18 , 0);
                node_ptr = module;
                r5u_b12_callee_002b2f54(&slot80, &node_ptr);
                r5u_b12_callee_00257ad8(&slot64, slot80);
                r5u_b12_callee_002579ec(&slot80);
                r5u_b12_callee_002579ec(&temp_slot);
                vec_begin = GT_LOAD_P(u8, decl->f_3c);
              }
              else
              {
                r5u_b12_callee_00358094(list_node);
                r5u_b12_callee_002579ec(&list_node->f_8);
                r5u_b12_callee_00257c54(list_node, 0xc, 4);
                vec_begin = GT_LOAD_P(u8, decl->f_3c);
              }
            }
            entry = (R5uB12Entry_002aae04 *)(void *)(vec_begin + offset);
            r5u_b12_callee_00381eb8(&str_slot, GT_LOAD_P(u8, entry->f_0), scratch);
            value = (R5uB12DumpValue_002aae04 *)r5u_b12_callee_00257c20(0x18, 4);
            r5u_b12_callee_00257828(value);
            GT_STORE_P(value->f_0 , r5u_b12_data_004d1e30);
            r5u_b12_callee_002aa214(&value->f_c, &entry->f_4);
            GT_STORE_P(value->f_0 , r5u_b12_data_004d1e58);
            value->f_10 = 0;
            r5u_b12_callee_00384f44(&value->f_14, &str_slot);
            node_ptr = value;
            r5u_b12_callee_002b2f54(&slot58, &node_ptr);
            r5u_b12_release_string(str_slot, alloc_tmp);
            dump_obj = slot64;
            if (slot64 == 0)
            {
              r5u_b12_callee_00257b7c(r5u_b12_str_004af9d8);
            }
            r5u_b12_callee_002b30ec(dump_obj, &slot58);
            r5u_b12_callee_002579ec(&slot58);
            r5u_b12_callee_002579ec(&slot5c);
          }
          r5u_b12_callee_002579ec(&slot60);
        }
        offset = offset + 0xc;
      }
      if (slot64 == 0)
      {
        r5u_b12_callee_00257b7c(r5u_b12_str_004af9d8);
      }
      else
      {
        module = (R5uB12DumpModule_002aae04 *)slot64;
        if (GT_LOAD_P(void, module->f_14) != GT_LOAD_P(void, module->f_18) && out_slot != (void *)&slot64)
        {
          r5u_b12_callee_00257ad8(out_slot, slot64);
        }
      }
      r5u_b12_callee_002579ec(&slot64);
    }
  }
  return out_slot;
}
