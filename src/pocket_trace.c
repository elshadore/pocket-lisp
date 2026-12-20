#include "pocket_internals.h"

void pk_stacktrace_internal_stack(Pocket lisp, PKAtom *ident, size_t index, size_t start, size_t finish) {
    pk_writer_string(lisp, pk_str("["));
    pk_writer_size_t(lisp, index);
    pk_writer_string(lisp, pk_str("] => "));
    pk_writer_atom_with_error_rules(lisp, ident);
    pk_writer_newline(lisp);

    size_t length = finish - start;
    for (size_t i = 0; i < length; ++i) {
        size_t index = length - i - 1;
        size_t abs = start + index;
        PKAtom *atom = lisp->stack.e[abs];
        pk_writer_string(lisp, pk_str("    ["));
        pk_writer_size_t(lisp, (finish - i));
        pk_writer_string(lisp, pk_str("]["));
        pk_writer_int(lisp, -((int)i + 1));
        pk_writer_string(lisp, pk_str("/"));
        pk_writer_int(lisp, ((int)i + 1));
        pk_writer_string(lisp, pk_str("] => "));
        pk_writer_atom_with_error_rules(lisp, atom);
        pk_writer_newline(lisp);
    }
}

void pk_stacktrace_internal(Pocket lisp, PKAtom *reason) {
    pk_writer_reset(lisp);

    pk_writer_string(lisp, pk_str("*~STACKTRACE~*"));
    if (!pk_atom_is_nil(reason)) {
        pk_writer_string(lisp, pk_str(" ("));
        pk_writer_atom_with_error_rules(lisp, reason);
        pk_writer_string(lisp, pk_str(")"));
    }

    pk_writer_newline(lisp);

    PKFrame *frame = &lisp->current_frame;
    pk_stacktrace_internal_stack(lisp, frame->ident, 0, frame->stack_offset, lisp->stack.count);

    for (size_t i = 0; i < lisp->frames.count; ++i) {
        size_t index = lisp->frames.count - i - 1;
        PKFrame *frame = &lisp->frames.e[index];
        pk_stacktrace_internal_stack(lisp, frame->ident, i + 1, frame->stack_offset, frame->stack_length);
    }
    
    pk_writer_string(lisp, pk_str("--STACKTRACE-END--"));
    
    pk_internal_print(lisp, pk_writer_str(lisp));

    pk_writer_reset(lisp);
}

void pk_debug_deinit(Pocket lisp) {
    pk_writer_reset(lisp);
    
    pk_writer_string(lisp, pk_str("*~DEBUG-DEINIT~*"));

    pk_writer_newline(lisp);
    size_t count = 0;

    for (PKPool *iter = lisp->pool; iter != NULL; iter = iter->next) {
        for (size_t i = 0; i < PK_POOL_MAX; ++i) {
            PKAtom *atom = &iter->e[i];
            if ((atom->header.type == PK_ATOMTY_FREE) || pk_atom_is_immortal(atom)) {
                continue;
            }
            PKStr ident = pk_ident_atomty(atom->header.type);
            pk_writer_string(lisp, pk_str("["));
            pk_writer_size_t(lisp, count);
            pk_writer_string(lisp, pk_str("] => <"));
            pk_writer_address(lisp, (size_t)atom);
            pk_writer_string(lisp, pk_str("> ["));
            pk_writer_string(lisp, (PKStr){.c = (char *)ident.c, .length = ident.length});
            pk_writer_string(lisp, pk_str("] "));
            switch (atom->header.type) {
                case PK_ATOMTY_STRING: {
                    pk_writer_string(lisp, atom->string.str);
                    break;
                }
                case PK_ATOMTY_KEYWORD: {
                    pk_writer_string(lisp, atom->keyword.name->str);
                    break;
                }
                case PK_ATOMTY_SYMBOL: {
                    PKAtomString *name = atom->symbol.name;
                    if (name->header.type == PK_ATOMTY_STRING) {
                        pk_writer_string(lisp, name->str);
                    }
                    break;
                }
                case PK_ATOMTY_NUMBER: {
                    if (atom->number.num.num_type == PK_NUMTY_INT) {
                        pk_writer_int(lisp, atom->number.num.as.i);
                    } else {
                        pk_writer_float(lisp, atom->number.num.as.f);
                    }
                    break;
                }
                case PK_ATOMTY_CONS: {
                    PKStr carty = pk_ident_atomty(atom->cons.car->header.type);
                    PKStr cdrty = pk_ident_atomty(atom->cons.cdr->header.type);
                    pk_writer_string(lisp, pk_str("[car] => "));
                    pk_writer_string(lisp, (PKStr){.c = (char *)carty.c, .length = carty.length});
                    pk_writer_string(lisp, pk_str(", [cdr] => "));
                    pk_writer_string(lisp, (PKStr){.c = (char *)cdrty.c, .length = cdrty.length});
                    break;
                }
                default: break;
            }
            pk_writer_newline(lisp);
            count += 1;
        }
    }

    pk_writer_string(lisp, pk_str("LEAKED: "));
    pk_writer_size_t(lisp, count);
    pk_writer_newline(lisp);

    pk_writer_string(lisp, pk_str("GC STATS:"));
    pk_writer_newline(lisp);
    pk_writer_string(lisp, pk_str("    AUTO: "));
    pk_writer_size_t(lisp, lisp->gc.auto_collections);
    pk_writer_newline(lisp);
    pk_writer_string(lisp, pk_str("    MANUAL: "));
    pk_writer_size_t(lisp, lisp->gc.manual_collections);
    pk_writer_newline(lisp);
    pk_writer_string(lisp, pk_str("    ATOMS COLLECTED: "));
    pk_writer_size_t(lisp, lisp->gc.atoms_collected);
    pk_writer_newline(lisp);
    
    pk_writer_string(lisp, pk_str("--DEBUG-DEINIT-END--"));
    
    pk_internal_print(lisp, pk_writer_str(lisp));

    pk_writer_reset(lisp);
}
