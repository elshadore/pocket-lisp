// #include "pocket_internals.h"

/* #define PK_PRETTY_NO_HEADER UINT32_MAX */

/* typedef enum PKDocType_ { */
/*     PK_DOCTY_NIL = 0, */
/*     PK_DOCTY_TEXT, */
/*     PK_DOCTY_ATOM, */
/*     PK_DOCTY_SHARED, */
/*     PK_DOCTY_BYTE, */
/*     PK_DOCTY_LINE, */
/*     PK_DOCTY_HARDLINE, */
/*     PK_DOCTY_CONCAT, */
/*     PK_DOCTY_NEST, */
/*     PK_DOCTY_ALIGN, */
/*     PK_DOCTY_GROUP, */
/* } PKDocType; */

/* typedef struct PKDoc_ { */
/*     pk_u8 type; */
/*     pk_u32 left; */
/*     pk_u32 right; */
/*     pk_u32 indent; */
/*     PKStr text; */
/*     PKAtom *atom; */
/* } PKDoc; */

/* typedef struct PKDocList_ { */
/*     PKDoc *e; */
/*     pk_u32 count; */
/*     pk_u32 capacity; */
/* } PKDocList; */

/* typedef struct PKRenderItem_ { */
/*     pk_u32 doc; */
/*     pk_u32 indent; */
/*     pk_u8 flat; */
/* } PKRenderItem; */

/* typedef struct PKRenderStack_ { */
/*     PKRenderItem *e; */
/*     pk_u32 count; */
/*     pk_u32 capacity; */
/* } PKRenderStack; */

/* typedef struct PKPrettyForm_ { */
/*     PKStr name; */
/*     pk_u32 header; */
/* } PKPrettyForm; */

/* PKPrettyForm PK_PRETTY_FORMS[] = { */
/*     {pk_str("progn"), 0}, */
/*     {pk_str("cond"), 0}, */
/*     {pk_str("let"), 1}, */
/*     {pk_str("let*"), 1}, */
/*     {pk_str("lambda"), 1}, */
/*     {pk_str("when"), 1}, */
/*     {pk_str("unless"), 1}, */
/*     {pk_str("while"), 1}, */
/*     {pk_str("dolist"), 1}, */
/*     {pk_str("dotimes"), 1}, */
/*     {pk_str("catch"), 1}, */
/*     {pk_str("block"), 1}, */
/*     {pk_str("flet"), 1}, */
/*     {pk_str("flet*"), 1}, */
/*     {pk_str("labels"), 1}, */
/*     {pk_str("defvar"), 2}, */
/*     {pk_str("defun"), 2}, */
/*     {pk_str("defmacro"), 2}, */
/* }; */

/* void pk_doc_list_init(Pocket lisp, PKDocList *docs) { */
/*     *docs = (PKDocList) {.e = NULL, .count = 0, .capacity = 0}; */
/*     docs->capacity = pk_grow_capacity(lisp, docs->capacity, 64); */
/*     docs->e = pk_malloc(lisp, docs->capacity * sizeof(PKDoc)); */
/*     docs->e[docs->count++] = (PKDoc) {.type = PK_DOCTY_NIL}; */
/* } */

/* void pk_doc_list_deinit(Pocket lisp, PKDocList *docs) { */
/*     pk_free(lisp, docs->e, docs->capacity * sizeof(PKDoc)); */
/*     *docs = (PKDocList) {.e = NULL, .count = 0, .capacity = 0}; */
/* } */

/* pk_u32 pk_doc_push(Pocket lisp, PKDocList *docs, PKDoc doc) { */
/*     if (docs->count >= docs->capacity) { */
/*         pk_u32 new_capacity = pk_grow_capacity(lisp, docs->capacity, 64); */
/*         docs->e = pk_realloc(lisp, docs->e, docs->capacity * sizeof(PKDoc), new_capacity * sizeof(PKDoc)); */
/*         docs->capacity = new_capacity; */
/*     } */
/*     docs->e[docs->count] = doc; */
/*     return docs->count++; */
/* } */

/* pk_u32 pk_doc_text(Pocket lisp, PKDocList *docs, PKStr text) { */
/*     return pk_doc_push(lisp, docs, (PKDoc) { */
/*         .type = PK_DOCTY_TEXT, */
/*         .text = text, */
/*     }); */
/* } */

/* pk_u32 pk_doc_atom(Pocket lisp, PKDocList *docs, PKAtom *atom) { */
/*     return pk_doc_push(lisp, docs, (PKDoc) { */
/*         .type = PK_DOCTY_ATOM, */
/*         .atom = atom, */
/*     }); */
/* } */

/* pk_u32 pk_doc_shared(Pocket lisp, PKDocList *docs, PKAtom *atom) { */
/*     return pk_doc_push(lisp, docs, (PKDoc) { */
/*         .type = PK_DOCTY_SHARED, */
/*         .atom = atom, */
/*     }); */
/* } */

/* pk_u32 pk_doc_byte(Pocket lisp, PKDocList *docs, pk_u32 byte) { */
/*     return pk_doc_push(lisp, docs, (PKDoc) { */
/*         .type = PK_DOCTY_BYTE, */
/*         .indent = byte, */
/*     }); */
/* } */

/* pk_u32 pk_doc_line(Pocket lisp, PKDocList *docs) { */
/*     return pk_doc_push(lisp, docs, (PKDoc) {.type = PK_DOCTY_LINE}); */
/* } */

/* pk_u32 pk_doc_hardline(Pocket lisp, PKDocList *docs) { */
/*     return pk_doc_push(lisp, docs, (PKDoc) {.type = PK_DOCTY_HARDLINE}); */
/* } */

/* pk_u32 pk_doc_concat(Pocket lisp, PKDocList *docs, pk_u32 left, pk_u32 right) { */
/*     if (left == 0) { */
/*         return right; */
/*     } */
/*     if (right == 0) { */
/*         return left; */
/*     } */
/*     return pk_doc_push(lisp, docs, (PKDoc) { */
/*         .type = PK_DOCTY_CONCAT, */
/*         .left = left, */
/*         .right = right, */
/*     }); */
/* } */

/* pk_u32 pk_doc_nest(Pocket lisp, PKDocList *docs, pk_u32 indent, pk_u32 child) { */
/*     if (child == 0) { */
/*         return 0; */
/*     } */
/*     return pk_doc_push(lisp, docs, (PKDoc) { */
/*         .type = PK_DOCTY_NEST, */
/*         .left = child, */
/*         .indent = indent, */
/*     }); */
/* } */

/* pk_u32 pk_doc_align(Pocket lisp, PKDocList *docs, pk_u32 child) { */
/*     if (child == 0) { */
/*         return 0; */
/*     } */
/*     return pk_doc_push(lisp, docs, (PKDoc) { */
/*         .type = PK_DOCTY_ALIGN, */
/*         .left = child, */
/*     }); */
/* } */

/* pk_u32 pk_doc_group(Pocket lisp, PKDocList *docs, pk_u32 child) { */
/*     if (child == 0) { */
/*         return 0; */
/*     } */
/*     return pk_doc_push(lisp, docs, (PKDoc) { */
/*         .type = PK_DOCTY_GROUP, */
/*         .left = child, */
/*     }); */
/* } */

/* bool pk_pretty_is_with(PKStr name) { */
/*     return (name.length >= 5) && (memcmp(name.c, "with-", 5) == 0); */
/* } */

/* pk_u32 pk_pretty_form_header(PKStr name) { */
/*     for (pk_u32 i = 0; i < pk_alen(PK_PRETTY_FORMS); ++i) { */
/*         if (pk_str_eq(name, PK_PRETTY_FORMS[i].name)) { */
/*             return PK_PRETTY_FORMS[i].header; */
/*         } */
/*     } */
/*     return pk_pretty_is_with(name) ? 1 : PK_PRETTY_NO_HEADER; */
/* } */

/* pk_u32 pk_doc_build_atom(Pocket lisp, PKDocList *docs, PKAtom *atom); */

/* pk_u32 pk_doc_build_generic(Pocket lisp, PKDocList *docs, PKAtom *atom) { */
/*     PKAtom *head = atom->cons.car; */
/*     pk_u32 result = pk_doc_text(lisp, docs, pk_str("(")); */
/*     result = pk_doc_concat(lisp, docs, result, pk_doc_build_atom(lisp, docs, head)); */

/*     pk_u32 args = 0; */
/*     PKAtom *iter = atom->cons.cdr; */
/*     bool cyclic = false; */

/*     while (pk_atom_is_cons(iter)) { */
/*         PKAtom *seen = pk_hashmap_get(lisp, &lisp->cloner, iter); */
/*         if (!pk_atom_is_undefined(seen)) { */
/*             cyclic = true; */
/*             break; */
/*         } */
/*         (void)pk_hashmap_insert(lisp, &lisp->cloner, iter, iter, PK_HASHMAP_INSERT_NORMAL); */
/*         pk_u32 item = pk_doc_build_atom(lisp, docs, iter->cons.car); */
/*         args = pk_doc_concat(lisp, docs, args, pk_doc_concat(lisp, docs, pk_doc_line(lisp, docs), item)); */
/*         iter = iter->cons.cdr; */
/*     } */

/*     if (cyclic) { */
/*         args = pk_doc_concat(lisp, docs, args, pk_doc_concat(lisp, docs, pk_doc_text(lisp, docs, pk_str(" ")), pk_doc_shared(lisp, docs, iter))); */
/*     } else if (!pk_atom_is_nil(iter)) { */
/*         args = pk_doc_concat(lisp, docs, args, pk_doc_concat(lisp, docs, pk_doc_text(lisp, docs, pk_str(" . ")), pk_doc_build_atom(lisp, docs, iter))); */
/*     } */

/*     if (pk_atom_is_symbol(head) || pk_atom_is_keyword(head)) { */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_align(lisp, docs, pk_doc_nest(lisp, docs, 1, args))); */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str(")"))); */
/*         return pk_doc_group(lisp, docs, result); */
/*     } */

/*     result = pk_doc_concat(lisp, docs, result, pk_doc_nest(lisp, docs, 1, args)); */
/*     result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str(")"))); */
/*     return pk_doc_align(lisp, docs, pk_doc_group(lisp, docs, result)); */
/* } */

/* pk_u32 pk_doc_build_body(Pocket lisp, PKDocList *docs, PKAtom *atom, pk_u32 header) { */
/*     pk_u32 result = pk_doc_text(lisp, docs, pk_str("(")); */
/*     result = pk_doc_concat(lisp, docs, result, pk_doc_build_atom(lisp, docs, atom->cons.car)); */

/*     pk_u32 body = 0; */
/*     pk_u32 count = 0; */
/*     PKAtom *iter = atom->cons.cdr; */
/*     bool cyclic = false; */

/*     while (pk_atom_is_cons(iter)) { */
/*         PKAtom *seen = pk_hashmap_get(lisp, &lisp->cloner, iter); */
/*         if (!pk_atom_is_undefined(seen)) { */
/*             cyclic = true; */
/*             break; */
/*         } */
/*         (void)pk_hashmap_insert(lisp, &lisp->cloner, iter, iter, PK_HASHMAP_INSERT_NORMAL); */
/*         pk_u32 item = pk_doc_build_atom(lisp, docs, iter->cons.car); */
/*         if (count < header) { */
/*             result = pk_doc_concat(lisp, docs, result, pk_doc_concat(lisp, docs, pk_doc_text(lisp, docs, pk_str(" ")), item)); */
/*         } else if (body == 0) { */
/*             body = item; */
/*         } else { */
/*             body = pk_doc_concat(lisp, docs, body, pk_doc_concat(lisp, docs, pk_doc_hardline(lisp, docs), item)); */
/*         } */
/*         count += 1; */
/*         iter = iter->cons.cdr; */
/*     } */

/*     if (cyclic) { */
/*         pk_u32 item = pk_doc_shared(lisp, docs, iter); */
/*         if (body == 0) { */
/*             body = item; */
/*         } else { */
/*             body = pk_doc_concat(lisp, docs, body, pk_doc_concat(lisp, docs, pk_doc_hardline(lisp, docs), item)); */
/*         } */
/*     } else if (!pk_atom_is_nil(iter)) { */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_concat(lisp, docs, pk_doc_text(lisp, docs, pk_str(" . ")), pk_doc_build_atom(lisp, docs, iter))); */
/*     } */

/*     if (body != 0) { */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_nest(lisp, docs, 2, pk_doc_concat(lisp, docs, pk_doc_hardline(lisp, docs), body))); */
/*     } */

/*     result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str(")"))); */
/*     return pk_doc_align(lisp, docs, pk_doc_group(lisp, docs, result)); */
/* } */

/* pk_u32 pk_doc_build_if(Pocket lisp, PKDocList *docs, PKAtom *atom) { */
/*     pk_u32 result = pk_doc_text(lisp, docs, pk_str("(")); */
/*     result = pk_doc_concat(lisp, docs, result, pk_doc_build_atom(lisp, docs, atom->cons.car)); */

/*     pk_u32 cond = 0; */
/*     pk_u32 then = 0; */
/*     pk_u32 els = 0; */
/*     pk_u32 count = 0; */
/*     PKAtom *iter = atom->cons.cdr; */
/*     bool cyclic = false; */

/*     while (pk_atom_is_cons(iter)) { */
/*         PKAtom *seen = pk_hashmap_get(lisp, &lisp->cloner, iter); */
/*         if (!pk_atom_is_undefined(seen)) { */
/*             cyclic = true; */
/*             break; */
/*         } */
/*         (void)pk_hashmap_insert(lisp, &lisp->cloner, iter, iter, PK_HASHMAP_INSERT_NORMAL); */
/*         pk_u32 item = pk_doc_build_atom(lisp, docs, iter->cons.car); */
/*         if (count == 0) { */
/*             cond = item; */
/*         } else if (count == 1) { */
/*             then = item; */
/*         } else if (els == 0) { */
/*             els = item; */
/*         } else { */
/*             els = pk_doc_concat(lisp, docs, els, pk_doc_concat(lisp, docs, pk_doc_line(lisp, docs), item)); */
/*         } */
/*         count += 1; */
/*         iter = iter->cons.cdr; */
/*     } */

/*     if (cyclic) { */
/*         pk_u32 item = pk_doc_shared(lisp, docs, iter); */
/*         if (els == 0) { */
/*             els = item; */
/*         } else { */
/*             els = pk_doc_concat(lisp, docs, els, pk_doc_concat(lisp, docs, pk_doc_line(lisp, docs), item)); */
/*         } */
/*     } */

/*     if (cond != 0) { */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str(" "))); */
/*         pk_u32 true_part = cond; */
/*         if (then != 0) { */
/*             true_part = pk_doc_concat(lisp, docs, true_part, pk_doc_concat(lisp, docs, pk_doc_line(lisp, docs), then)); */
/*         } */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_align(lisp, docs, true_part)); */
/*     } */

/*     if (els != 0) { */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_nest(lisp, docs, 2, pk_doc_concat(lisp, docs, pk_doc_line(lisp, docs), els))); */
/*     } */

/*     result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str(")"))); */
/*     return pk_doc_align(lisp, docs, pk_doc_group(lisp, docs, result)); */
/* } */

/* pk_u32 pk_doc_build_cons(Pocket lisp, PKDocList *docs, PKAtom *atom) { */
/*     PKAtom *head = atom->cons.car; */
/*     if (pk_atom_is_symbol(head)) { */
/*         PKStr name = ((PKAtomSymbol *)head)->name->str; */
/*         if (pk_str_eq(name, pk_str("if"))) { */
/*             return pk_doc_build_if(lisp, docs, atom); */
/*         } */
/*         pk_u32 header = pk_pretty_form_header(name); */
/*         if (header != PK_PRETTY_NO_HEADER) { */
/*             return pk_doc_build_body(lisp, docs, atom, header); */
/*         } */
/*     } */
/*     return pk_doc_build_generic(lisp, docs, atom); */
/* } */

/* pk_u32 pk_doc_build_array(Pocket lisp, PKDocList *docs, PKAtom *atom) { */
/*     PKArray *array = &atom->array.atoms; */
/*     pk_u32 result = pk_doc_text(lisp, docs, pk_str("&<Array::(")); */
/*     pk_u32 args = 0; */

/*     for (pk_u32 i = 0; i < array->count; ++i) { */
/*         if (i != 0) { */
/*             args = pk_doc_concat(lisp, docs, args, pk_doc_line(lisp, docs)); */
/*         } */
/*         args = pk_doc_concat(lisp, docs, args, pk_doc_build_atom(lisp, docs, array->e[i])); */
/*     } */

/*     result = pk_doc_concat(lisp, docs, result, pk_doc_align(lisp, docs, args)); */
/*     result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str(")>"))); */
/*     return pk_doc_group(lisp, docs, result); */
/* } */

/* pk_u32 pk_doc_build_blob(Pocket lisp, PKDocList *docs, PKAtom *atom) { */
/*     PKBlob blob = atom->blob.bytes; */
/*     pk_u32 result = pk_doc_text(lisp, docs, pk_str("[")); */
/*     pk_u32 args = 0; */

/*     for (pk_u32 i = 0; i < blob.length; ++i) { */
/*         if (i != 0) { */
/*             args = pk_doc_concat(lisp, docs, args, pk_doc_line(lisp, docs)); */
/*         } */
/*         args = pk_doc_concat(lisp, docs, args, pk_doc_byte(lisp, docs, blob.e[i])); */
/*     } */

/*     result = pk_doc_concat(lisp, docs, result, pk_doc_align(lisp, docs, args)); */
/*     result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str("]"))); */
/*     return pk_doc_group(lisp, docs, result); */
/* } */

/* pk_u32 pk_doc_build_object(Pocket lisp, PKDocList *docs, PKAtom *atom) { */
/*     PKAtomObject *object = (PKAtomObject *)atom; */
/*     PKAtomSymbol *type = pk_atom_object_deref(object)->as.type; */
/*     PKHashmap *map = &object->props; */

/*     pk_u32 result = pk_doc_text(lisp, docs, pk_str("&<Object:")); */
/*     result = pk_doc_concat(lisp, docs, result, pk_doc_atom(lisp, docs, (PKAtom *)type)); */

/*     if (map->count > 0) { */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str("::("))); */
/*         pk_u32 args = 0; */
/*         bool first = true; */
/*         for (pk_u32 i = 0; i < map->capacity; ++i) { */
/*             PKHashmapSlot *slot = &map->e[i]; */
/*             if (slot->state == PK_HASHMAP_SLOT_OCCUPIED) { */
/*                 if (!first) { */
/*                     args = pk_doc_concat(lisp, docs, args, pk_doc_line(lisp, docs)); */
/*                 } */
/*                 pk_u32 item = pk_doc_build_atom(lisp, docs, slot->key); */
/*                 item = pk_doc_concat(lisp, docs, item, pk_doc_concat(lisp, docs, pk_doc_text(lisp, docs, pk_str(" ")), pk_doc_build_atom(lisp, docs, slot->value))); */
/*                 args = pk_doc_concat(lisp, docs, args, item); */
/*                 first = false; */
/*             } */
/*         } */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_align(lisp, docs, args)); */
/*         result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str(")"))); */
/*     } */

/*     result = pk_doc_concat(lisp, docs, result, pk_doc_text(lisp, docs, pk_str(">"))); */
/*     return pk_doc_group(lisp, docs, result); */
/* } */

/* pk_u32 pk_doc_build_atom(Pocket lisp, PKDocList *docs, PKAtom *atom) { */
/*     switch (atom->header.type) { */
/*         case PK_ATOMTY_CONS: { */
/*             PKAtom *seen = pk_hashmap_get(lisp, &lisp->cloner, atom); */
/*             if (!pk_atom_is_undefined(seen)) { */
/*                 return pk_doc_shared(lisp, docs, atom); */
/*             } */
/*             (void)pk_hashmap_insert(lisp, &lisp->cloner, atom, atom, PK_HASHMAP_INSERT_NORMAL); */
/*             return pk_doc_build_cons(lisp, docs, atom); */
/*         } */
/*         case PK_ATOMTY_ARRAY: { */
/*             PKAtom *seen = pk_hashmap_get(lisp, &lisp->cloner, atom); */
/*             if (!pk_atom_is_undefined(seen)) { */
/*                 return pk_doc_shared(lisp, docs, atom); */
/*             } */
/*             (void)pk_hashmap_insert(lisp, &lisp->cloner, atom, atom, PK_HASHMAP_INSERT_NORMAL); */
/*             return pk_doc_build_array(lisp, docs, atom); */
/*         } */
/*         case PK_ATOMTY_OBJECT: { */
/*             PKAtom *seen = pk_hashmap_get(lisp, &lisp->cloner, atom); */
/*             if (!pk_atom_is_undefined(seen)) { */
/*                 return pk_doc_shared(lisp, docs, atom); */
/*             } */
/*             (void)pk_hashmap_insert(lisp, &lisp->cloner, atom, atom, PK_HASHMAP_INSERT_NORMAL); */
/*             return pk_doc_build_object(lisp, docs, atom); */
/*         } */
/*         case PK_ATOMTY_BLOB: { */
/*             return pk_doc_build_blob(lisp, docs, atom); */
/*         } */
/*         default: { */
/*             return pk_doc_atom(lisp, docs, atom); */
/*         } */
/*     } */
/* } */

/* void pk_render_push(Pocket lisp, PKRenderStack *stack, PKRenderItem item) { */
/*     if (stack->count >= stack->capacity) { */
/*         pk_u32 new_capacity = pk_grow_capacity(lisp, stack->capacity, 64); */
/*         stack->e = pk_realloc(lisp, stack->e, stack->capacity * sizeof(PKRenderItem), new_capacity * sizeof(PKRenderItem)); */
/*         stack->capacity = new_capacity; */
/*     } */
/*     stack->e[stack->count++] = item; */
/* } */

/* void pk_render_stack_deinit(Pocket lisp, PKRenderStack *stack) { */
/*     pk_free(lisp, stack->e, stack->capacity * sizeof(PKRenderItem)); */
/*     *stack = (PKRenderStack) {.e = NULL, .count = 0, .capacity = 0}; */
/* } */

/* void pk_pretty_emit_shared(Pocket lisp, PKAtom *atom) { */
/*     if (pk_atom_is_object(atom)) { */
/*         pk_writer_atom_object_recursive(lisp, (PKAtomObject *)atom); */
/*     } else { */
/*         pk_writer_simple_object(lisp, atom, pk_ident_type(pk_atom_typeof(atom))); */
/*     } */
/* } */

/* void pk_pretty_emit(Pocket lisp, PKDoc *doc) { */
/*     switch (doc->type) { */
/*         case PK_DOCTY_TEXT: { */
/*             pk_writer_string(lisp, doc->text); */
/*             break; */
/*         } */
/*         case PK_DOCTY_ATOM: { */
/*             pk_writer_write_atom(lisp, doc->atom); */
/*             break; */
/*         } */
/*         case PK_DOCTY_SHARED: { */
/*             pk_pretty_emit_shared(lisp, doc->atom); */
/*             break; */
/*         } */
/*         case PK_DOCTY_BYTE: { */
/*             pk_writer_u32(lisp, doc->indent); */
/*             break; */
/*         } */
/*         default: { */
/*             break; */
/*         } */
/*     } */
/* } */

/* pk_u32 pk_pretty_measure(Pocket lisp, PKDoc *doc) { */
/*     pk_u32 save = pk_writer_save(lisp); */
/*     pk_pretty_emit(lisp, doc); */
/*     pk_u32 length = lisp->writer.count - save; */
/*     pk_writer_restore(lisp, save); */
/*     return length; */
/* } */

/* bool pk_pretty_fits(Pocket lisp, PKDocList *docs, pk_u32 width, pk_u32 column, PKRenderStack *stack, pk_u32 stack_count, PKRenderItem first, PKRenderStack *scan) { */
/*     pk_i32 remaining = (pk_i32)width - (pk_i32)column; */
/*     scan->count = 0; */
/*     pk_render_push(lisp, scan, first); */

/*     while (true) { */
/*         PKRenderItem item; */
/*         if (scan->count > 0) { */
/*             item = scan->e[--scan->count]; */
/*         } else if (stack_count > 0) { */
/*             item = stack->e[--stack_count]; */
/*         } else { */
/*             return true; */
/*         } */

/*         PKDoc *doc = &docs->e[item.doc]; */

/*         switch (doc->type) { */
/*             case PK_DOCTY_NIL: { */
/*                 break; */
/*             } */
/*             case PK_DOCTY_TEXT: { */
/*                 remaining -= (pk_i32)doc->text.length; */
/*                 if (remaining < 0) { */
/*                     return false; */
/*                 } */
/*                 break; */
/*             } */
/*             case PK_DOCTY_ATOM: */
/*             case PK_DOCTY_SHARED: */
/*             case PK_DOCTY_BYTE: { */
/*                 remaining -= (pk_i32)pk_pretty_measure(lisp, doc); */
/*                 if (remaining < 0) { */
/*                     return false; */
/*                 } */
/*                 break; */
/*             } */
/*             case PK_DOCTY_LINE: { */
/*                 if (item.flat) { */
/*                     remaining -= 1; */
/*                     if (remaining < 0) { */
/*                         return false; */
/*                     } */
/*                 } else { */
/*                     return true; */
/*                 } */
/*                 break; */
/*             } */
/*             case PK_DOCTY_HARDLINE: { */
/*                 return true; */
/*             } */
/*             case PK_DOCTY_CONCAT: { */
/*                 pk_render_push(lisp, scan, (PKRenderItem) {.doc = doc->right, .indent = item.indent, .flat = item.flat}); */
/*                 pk_render_push(lisp, scan, (PKRenderItem) {.doc = doc->left, .indent = item.indent, .flat = item.flat}); */
/*                 break; */
/*             } */
/*             case PK_DOCTY_NEST: { */
/*                 pk_render_push(lisp, scan, (PKRenderItem) {.doc = doc->left, .indent = item.indent + doc->indent, .flat = item.flat}); */
/*                 break; */
/*             } */
/*             case PK_DOCTY_ALIGN: { */
/*                 pk_render_push(lisp, scan, (PKRenderItem) {.doc = doc->left, .indent = item.indent, .flat = item.flat}); */
/*                 break; */
/*             } */
/*             case PK_DOCTY_GROUP: { */
/*                 pk_render_push(lisp, scan, (PKRenderItem) {.doc = doc->left, .indent = item.indent, .flat = 1}); */
/*                 break; */
/*             } */
/*             default: { */
/*                 break; */
/*             } */
/*         } */
/*     } */
/* } */

/* void pk_pretty_indent(Pocket lisp, pk_u32 indent) { */
/*     for (pk_u32 i = 0; i < indent; ++i) { */
/*         pk_writer_char(lisp, ' '); */
/*     } */
/* } */

/* void pk_pretty_render(Pocket lisp, PKDocList *docs, pk_u32 root, pk_u32 width) { */
/*     PKRenderStack stack = {.e = NULL, .count = 0, .capacity = 0}; */
/*     PKRenderStack scan = {.e = NULL, .count = 0, .capacity = 0}; */
/*     pk_u32 column = 0; */

/*     pk_render_push(lisp, &stack, (PKRenderItem) {.doc = root, .indent = 0, .flat = 0}); */

/*     while (stack.count > 0) { */
/*         PKRenderItem item = stack.e[--stack.count]; */
/*         PKDoc *doc = &docs->e[item.doc]; */

/*         switch (doc->type) { */
/*             case PK_DOCTY_NIL: { */
/*                 break; */
/*             } */
/*             case PK_DOCTY_TEXT: */
/*             case PK_DOCTY_ATOM: */
/*             case PK_DOCTY_SHARED: */
/*             case PK_DOCTY_BYTE: { */
/*                 pk_u32 save = pk_writer_save(lisp); */
/*                 pk_pretty_emit(lisp, doc); */
/*                 column += lisp->writer.count - save; */
/*                 break; */
/*             } */
/*             case PK_DOCTY_LINE: { */
/*                 if (item.flat) { */
/*                     pk_writer_char(lisp, ' '); */
/*                     column += 1; */
/*                 } else { */
/*                     pk_writer_newline(lisp); */
/*                     pk_pretty_indent(lisp, item.indent); */
/*                     column = item.indent; */
/*                 } */
/*                 break; */
/*             } */
/*             case PK_DOCTY_HARDLINE: { */
/*                 pk_writer_newline(lisp); */
/*                 pk_pretty_indent(lisp, item.indent); */
/*                 column = item.indent; */
/*                 break; */
/*             } */
/*             case PK_DOCTY_CONCAT: { */
/*                 pk_render_push(lisp, &stack, (PKRenderItem) {.doc = doc->right, .indent = item.indent, .flat = item.flat}); */
/*                 pk_render_push(lisp, &stack, (PKRenderItem) {.doc = doc->left, .indent = item.indent, .flat = item.flat}); */
/*                 break; */
/*             } */
/*             case PK_DOCTY_NEST: { */
/*                 pk_render_push(lisp, &stack, (PKRenderItem) {.doc = doc->left, .indent = item.indent + doc->indent, .flat = item.flat}); */
/*                 break; */
/*             } */
/*             case PK_DOCTY_ALIGN: { */
/*                 pk_render_push(lisp, &stack, (PKRenderItem) {.doc = doc->left, .indent = column, .flat = item.flat}); */
/*                 break; */
/*             } */
/*             case PK_DOCTY_GROUP: { */
/*                 PKRenderItem first = {.doc = doc->left, .indent = item.indent, .flat = 1}; */
/*                 if (pk_pretty_fits(lisp, docs, width, column, &stack, stack.count, first, &scan)) { */
/*                     pk_render_push(lisp, &stack, first); */
/*                 } else { */
/*                     pk_render_push(lisp, &stack, (PKRenderItem) {.doc = doc->left, .indent = item.indent, .flat = 0}); */
/*                 } */
/*                 break; */
/*             } */
/*             default: { */
/*                 break; */
/*             } */
/*         } */
/*     } */

/*     pk_render_stack_deinit(lisp, &stack); */
/*     pk_render_stack_deinit(lisp, &scan); */
/* } */

/* void pk_pretty_atom(Pocket lisp, PKAtom *atom, pk_u32 width) { */
/*     PKDocList docs; */
/*     pk_doc_list_init(lisp, &docs); */

/*     pk_hashmap_deinit(lisp, &lisp->cloner); */
/*     pk_u32 root = pk_doc_build_atom(lisp, &docs, atom); */
/*     pk_pretty_render(lisp, &docs, root, width); */
/*     pk_hashmap_deinit(lisp, &lisp->cloner); */

/*     pk_doc_list_deinit(lisp, &docs); */
/* } */


/* /\* void pk_my_pretty(Pocket lisp, PKAtom *atom) { *\/ */
/* /\*     pk_writer_reset(lisp); *\/ */
/* /\* } *\/ */
