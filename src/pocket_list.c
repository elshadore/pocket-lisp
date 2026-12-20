#include "pocket_internals.h"

PKAtomCons *pk_atom_cons(Pocket lisp, PKAtom *car, PKAtom *cdr) {
    PKAtomCons *result = (PKAtomCons *)pk_atom_alloc(lisp);
    
    result->header.type = PK_ATOMTY_CONS;
    result->car = car;
    result->cdr = cdr;
    
    return result;
}

PKAtom *pk_atom_car(Pocket lisp, PKAtom *atom, PKAtom *or) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: return or;
        case PK_ATOMTY_CONS: return atom->cons.car;
        default:{
            PKStr ty = pk_ident_atomty(atom->header.type);
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_car: expected a cons or nil, got "));
            pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
            pk_error_writer(lisp);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_atom_cdr(Pocket lisp, PKAtom *atom, PKAtom *or) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: return or;
        case PK_ATOMTY_CONS: return atom->cons.cdr;
        default:{
            PKStr ty = pk_ident_atomty(atom->header.type);
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_cdr: expected a cons or nil, got "));
            pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
            pk_error_writer(lisp);
            return &PK_ATOM_NIL;
        }
    }
}

PKAtom *pk_atom_car_strict(Pocket lisp, PKAtom *atom) {
    PKAtomCons *cons = pk_atom_assert_cons(lisp, atom);
    return cons->car;
}

PKAtom *pk_atom_cdr_strict(Pocket lisp, PKAtom *atom) {
    PKAtomCons *cons = pk_atom_assert_cons(lisp, atom);
    return cons->cdr;
}

// Returns the second element of a list and asserts the list is 2 in length
// (x) -> errors
// (x *result*) -> *result*
// (x *result* y) -> errors
PKAtom *pk_atom_second_strict(Pocket lisp, PKAtom *atom) {
    PKAtomCons *a = pk_atom_assert_cons(lisp, atom->cons.cdr);
    PKAtom *expression = a->car;
    pk_atom_assert_nil(lisp, a->cdr);
    return expression;
}

PKAtom *pk_atom_set_car(Pocket lisp, PKAtom *atom, PKAtom *new_car) {
    PKAtomCons *cons = pk_atom_assert_cons(lisp, atom);
    PKAtom *result = cons->car;
    cons->car = new_car;
    return result;
}

PKAtom *pk_atom_set_cdr(Pocket lisp, PKAtom *atom, PKAtom *new_cdr) {
    PKAtomCons *cons = pk_atom_assert_cons(lisp, atom);
    PKAtom *result = cons->cdr;
    cons->cdr = new_cdr;
    return result;
}

PKAtomCons *pk_atom_list1(Pocket lisp, PKAtom *first) {
    return pk_atom_cons(lisp, first, &PK_ATOM_NIL);
}
    
PKAtomCons *pk_atom_list2(Pocket lisp, PKAtom *first, PKAtom *second) {
    PKAtomCons *b = pk_atom_cons(lisp, second, &PK_ATOM_NIL);
    PKAtomCons *a = pk_atom_cons(lisp, first, (PKAtom *)b);
    return a;
}

PKAtomCons *pk_atom_list3(Pocket lisp, PKAtom *first, PKAtom *second, PKAtom *third) {
    PKAtomCons *c = pk_atom_cons(lisp, third, &PK_ATOM_NIL);
    PKAtomCons *b = pk_atom_cons(lisp, second, (PKAtom *)c);
    PKAtomCons *a = pk_atom_cons(lisp, first, (PKAtom *)b);
    return a;
}

PKAtom *pk_atom_list(Pocket lisp, PKAtoms atoms) {
    if (atoms.length == 0) {
        return &PK_ATOM_NIL;
    }
    
    PKAccum acc = pk_accum_new(lisp);
    for (size_t i = 0; i < atoms.length; ++i) {
        pk_accum_push(&acc, atoms.e[i]);
    }
    
    return acc.head;
}

PKAtom *pk_atom_list_make(Pocket lisp, size_t count, PKAtom *fill) {
    if (count == 0) {
        return &PK_ATOM_NIL;
    }

    PKAccum acc = pk_accum_new(lisp);
    for (size_t i = 0; i < count; ++i) {
        pk_accum_push(&acc, fill);
    }

    return acc.head;
}

PKAtom *pk_atom_list_rev(Pocket lisp, PKAtoms atoms) {
    if (atoms.length == 0) {
        return &PK_ATOM_NIL;
    }
    
    PKAccum acc = pk_accum_new(lisp);
    for (size_t i = 0; i < atoms.length; ++i) {
        size_t index = atoms.length - i - 1;
        pk_accum_push(&acc, atoms.e[index]);
    }
    
    return acc.head;
}

PKAtom *pk_atom_list_packed(Pocket lisp, PKAtoms atoms) {
    if (atoms.length == 0) {
        return &PK_ATOM_NIL;
    }
    
    PKAccum acc = pk_accum_new(lisp);
    for (size_t i = 0; i < (atoms.length - 1); ++i) {
        pk_accum_push(&acc, atoms.e[i]);
    }
    if (atoms.length > 1) {
        acc.tail->cons.cdr = atoms.e[atoms.length - 1];
    }
    return acc.head;
}

PKAtom *pk_atom_list_rev_packed(Pocket lisp, PKAtoms atoms) {
    if (atoms.length == 0) {
        return &PK_ATOM_NIL;
    }
    
    PKAccum acc = pk_accum_new(lisp);
    for (size_t i = 0; i < (atoms.length - 1); ++i) {
        size_t index = atoms.length - i - 1;
        pk_accum_push(&acc, atoms.e[index]);
    }
    if (atoms.length > 1) {
        acc.tail->cons.cdr = atoms.e[0];
    }
    return acc.head;
}

void pk_atom_list_flatten_logic(Pocket lisp, PKAccum *acc, PKAtom *atom) {
    switch (atom->header.type) {
        case PK_ATOMTY_NIL: {
            return;
        }
        case PK_ATOMTY_CONS: {
            PKAtom *iter = atom;
            while (pk_atom_is_cons(iter)) {
                pk_accum_push(acc, iter->cons.car);
                iter = iter->cons.cdr;
            }
            break;
        }
        default: {
            PKStr ty = pk_ident_atomty(atom->header.type);
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_list_flatten: expected a list, got "));
            pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
            pk_error_writer(lisp);
            break;
        }
    }
}

PKAtom *pk_atom_list_flatten_atom(Pocket lisp, PKAtom *list) {
    PKAccum acc = pk_accum_new(lisp);
    
    PKAtom *iter = list;
    while (pk_atom_is_cons(iter)) {
        pk_atom_list_flatten_logic(lisp, &acc, iter->cons.car);
        iter = iter->cons.cdr;
    }
    
    return acc.head;
}
    
PKAtom *pk_atom_list_flatten(Pocket lisp, PKAtoms lists) {
    if (lists.length == 0) {
        return &PK_ATOM_NIL;
    }
    
    PKAccum acc = pk_accum_new(lisp);
    for (size_t i = 0; i < lists.length; ++i) {
        pk_atom_list_flatten_logic(lisp, &acc, lists.e[i]);
    }
    return acc.head;
}

PKAtom *pk_atom_to_list_bytes(Pocket lisp, PKBlob bytes) {
    PKAccum acc = pk_accum_new(lisp);
    for (size_t i = 0; i < bytes.length; ++i) {
        pk_accum_push(&acc, (PKAtom *)pk_atom_byte(lisp, bytes.e[i]));
    }
    return acc.head;
}

PKAtom *pk_atom_list_cat(Pocket lisp, PKAtoms atoms) {
    if (atoms.length == 0) {
        return &PK_ATOM_NIL;
    }

    PKAccum acc = pk_accum_new(lisp);
    for (size_t i = 0; i < atoms.length; ++i) {
        PKAtom *atom = atoms.e[i];
        switch (atom->header.type) {
            case PK_ATOMTY_NIL: {
                continue;
            }
            case PK_ATOMTY_CONS: {
                PKAtom *iter = atom;
                while (pk_atom_is_cons(iter)) {
                    pk_accum_push(&acc, iter->cons.car);
                    iter = iter->cons.cdr;
                }
                if (!pk_atom_is_nil(iter)) {
                    PKStr ty = pk_ident_atomty(iter->header.type);
                    pk_writer_reset(lisp);
                    pk_writer_string(lisp, pk_str("pk_atom_list_cat: expected a proper list, got "));
                    pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
                    pk_error_writer(lisp);
                    return &PK_ATOM_NIL;
                }
                break;
            }
            default: {
                PKStr ty = pk_ident_atomty(atom->header.type);
                pk_writer_reset(lisp);
                pk_writer_string(lisp, pk_str("pk_atom_list_cat: expected a list or nil, got "));
                pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
                pk_error_writer(lisp);
                return &PK_ATOM_NIL;
            }
        }
    }
    return acc.head;
}

PKAtomCons *pk_atom_list_last_cons(Pocket lisp, PKAtomCons *cons) {
    if (pk_atom_is_cons(cons->cdr)) {
        return pk_atom_list_last_cons(lisp, (PKAtomCons *)cons->cdr);
    } else {
        return cons;
    }
}

void pk_atom_list_append(Pocket lisp, PKAtomCons *cons, PKAtom *atom) {
    PKAtomCons *last = pk_atom_list_last_cons(lisp, cons);
    last->cdr = (PKAtom *)pk_atom_list1(lisp, atom);
}

PKAtom *pk_atom_list_reverse(Pocket lisp, PKAtom *list) {
    PKAtom *acc = &PK_ATOM_NIL;
    PKAtom *iter = list;
    while (pk_atom_is_cons(iter)) {
        acc = (PKAtom *)pk_atom_cons(lisp, iter->cons.car, acc);
        iter = iter->cons.cdr;
    }
    return acc;
}

PKAtom *pk_atom_assoc(Pocket lisp, PKAtom *alist, PKAtom *key) {
    PKAtom *iter = alist;

    while (pk_atom_is_cons(iter)) {
        PKAtom *entry = iter->cons.car;

        if (pk_atom_is_cons(entry)) {
            if (pk_atom_eq(lisp, entry->cons.car, key)) {
                return entry;
            }
        } else if (!pk_atom_is_nil(entry)) {
            PKStr ty = pk_ident_atomty(entry->header.type);
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_assoc: expected a cons entry, got "));
            pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
            pk_error_writer(lisp);
            return &PK_ATOM_NIL;
        }

        iter = iter->cons.cdr;
    }

    if (!pk_atom_is_nil(iter)) {
        PKStr ty = pk_ident_atomty(iter->header.type);
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("pk_atom_assoc: expected a list, got "));
        pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
        pk_error_writer(lisp);
        return &PK_ATOM_NIL;
    }

    return &PK_ATOM_NIL;
}

PKAtom *pk_atom_alist_to_plist(Pocket lisp, PKAtom *alist) {
    PKAccum acc = pk_accum_new(lisp);
    PKAtom *iter = alist;

    while (pk_atom_is_cons(iter)) {
        PKAtom *entry = iter->cons.car;

        if (!pk_atom_is_cons(entry)) {
            PKStr ty = pk_ident_atomty(entry->header.type);
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_alist_to_plist: expected a cons entry, got "));
            pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
            pk_error_writer(lisp);
            return &PK_ATOM_NIL;
        }

        PKAtom *key = entry->cons.car;
        PKAtom *value = entry->cons.cdr;

        if (pk_atom_is_cons(value)) {
            PKStr ty = pk_ident_atomty(value->header.type);
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_alist_to_plist: expected an atom entry value, got "));
            pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
            pk_error_writer(lisp);
            return &PK_ATOM_NIL;
        }

        pk_accum_push(&acc, key);
        pk_accum_push(&acc, value);

        iter = iter->cons.cdr;
    }

    if (!pk_atom_is_nil(iter)) {
        PKStr ty = pk_ident_atomty(iter->header.type);
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("pk_atom_alist_to_plist: expected a proper list, got "));
        pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
        pk_error_writer(lisp);
        return &PK_ATOM_NIL;
    }

    return acc.head;
}

PKAtom *pk_atom_plist_to_alist(Pocket lisp, PKAtom *plist) {
    PKAccum acc = pk_accum_new(lisp);
    PKAtom *iter = plist;

    while (pk_atom_is_cons(iter)) {
        PKAtom *key = iter->cons.car;

        if (pk_atom_is_cons(key)) {
            PKStr ty = pk_ident_atomty(key->header.type);
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_plist_to_alist: expected an atom key, got "));
            pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
            pk_error_writer(lisp);
            return &PK_ATOM_NIL;
        }

        if (!pk_atom_is_cons(iter->cons.cdr)) {
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_plist_to_alist: key is missing a value"));
            pk_error_writer(lisp);
            return &PK_ATOM_NIL;
        }

        PKAtomCons *rest = (PKAtomCons *)iter->cons.cdr;
        PKAtom *value = rest->car;

        if (pk_atom_is_cons(value)) {
            PKStr ty = pk_ident_atomty(value->header.type);
            pk_writer_reset(lisp);
            pk_writer_string(lisp, pk_str("pk_atom_plist_to_alist: expected an atom value, got "));
            pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
            pk_error_writer(lisp);
            return &PK_ATOM_NIL;
        }

        pk_accum_push(&acc, (PKAtom *)pk_atom_cons(lisp, key, value));

        iter = rest->cdr;
    }

    if (!pk_atom_is_nil(iter)) {
        PKStr ty = pk_ident_atomty(iter->header.type);
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("pk_atom_plist_to_alist: expected a proper list, got "));
        pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
        pk_error_writer(lisp);
        return &PK_ATOM_NIL;
    }

    return acc.head;
}

void pk_atom_list_to_array(Pocket lisp, PKAtom *list, PKArray *array) {
    PKAtom *iter = list;
    while (pk_atom_is_cons(iter)) {
        pk_array_push(lisp, array, iter->cons.car, 8);
        iter = iter->cons.cdr;
    }
}

PKAtom *pk_atom_list_el(Pocket lisp, PKAtom *list, size_t index) {
    PKAtom *iter = list;
    size_t counter = 0;
    
    while (pk_atom_is_cons(iter)) {
        if (counter == index) {
            return iter->cons.car;
        }
        counter += 1;
        iter = iter->cons.cdr;
    }

    pk_errors(lisp, pk_str("list too short"));
    
    return &PK_ATOM_NIL;
}

PKAtom *pk_atom_list_el_or(Pocket lisp, PKAtom *list, size_t index, PKAtom *or) {
    (void)lisp;
    PKAtom *iter = list;
    size_t counter = 0;

    while (pk_atom_is_cons(iter)) {
        if (counter == index) {
            return iter->cons.car;
        }
        counter += 1;
        iter = iter->cons.cdr;
    }

    return or;
}

size_t pk_atom_list_length(Pocket lisp, PKAtom *list) {
    (void)lisp;
    
    PKAtom *iter = list;
    size_t counter = 0;
    
    while (pk_atom_is_cons(iter)) {
        counter += 1;
        iter = iter->cons.cdr;
    }

    return counter;
}

bool pk_atom_list_is_element(Pocket lisp, PKAtom *list, PKAtom *key) {
    PKAtom *iter = list;
    
    while (pk_atom_is_cons(iter)) {
        if (pk_atom_eq(lisp, iter->cons.car, key)) {
            return true;
        }
        iter = iter->cons.cdr;
    }

    return false;
}

PKAtom *pk_atom_list_split(Pocket lisp, PKAtom *list, PKAtom *pattern, bool trim) {
    PKAccum acc = pk_accum_new(lisp);
    PKAccum chunk = pk_accum_new(lisp);
    PKAtom *iter = list;

    while (pk_atom_is_cons(iter)) {
        if (pk_atom_eq(lisp, iter->cons.car, pattern)) {
            if (!trim || !pk_atom_is_nil(chunk.head)) {
                pk_accum_push(&acc, chunk.head);
                chunk = pk_accum_new(lisp);
            }
        } else {
            pk_accum_push(&chunk, iter->cons.car);
        }
        iter = iter->cons.cdr;
    }

    if (!trim || !pk_atom_is_nil(chunk.head)) {
        pk_accum_push(&acc, chunk.head);
    }

    return acc.head;
}

PKAtom *pk_atom_list_map(Pocket lisp, PKAtom *list, PKAtom *function) {
    PKAccum acc = pk_accum_new(lisp);
    PKAtom *iter = list;
    
    pk_push_nil(lisp);
    
    while (pk_atom_is_cons(iter)) {
        pk_stack_push(lisp, iter->cons.car);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 1);
        PKAtom *result = pk_stack_head_pop(lisp);
        pk_accum_push(&acc, result);
        
        pk_pop(lisp);
        pk_stack_push(lisp, acc.head);
        
        iter = iter->cons.cdr;
    }
    
    PKAtom *result = acc.head;
    pk_pop(lisp);
    
    return result;
}

PKAtom *pk_atom_list_filter(Pocket lisp, PKAtom *list, PKAtom *function) {
    PKAccum acc = pk_accum_new(lisp);
    PKAtom *iter = list;
    
    pk_push_nil(lisp);
    
    while (pk_atom_is_cons(iter)) {
        pk_stack_push(lisp, iter->cons.car);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 1);
        PKAtom *result = pk_stack_head_pop(lisp);
        if (pk_atom_is_true(result)) {
            pk_accum_push(&acc, iter->cons.car);
            
            pk_pop(lisp);
            pk_stack_push(lisp, acc.head);
        }
        iter = iter->cons.cdr;
    }
    
    PKAtom *result = acc.head;
    pk_pop(lisp);
    
    return result;
}

PKAtom *pk_atom_list_fap(Pocket lisp, PKAtom *list, PKAtom *function) {
    PKAccum acc = pk_accum_new(lisp);
    PKAtom *iter = list;
    
    pk_push_nil(lisp);
    
    while (pk_atom_is_cons(iter)) {
        pk_stack_push(lisp, iter->cons.car);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 1);
        PKAtom *result = pk_stack_head_pop(lisp);
        if (pk_atom_is_true(result)) {
            pk_accum_push(&acc, result);
            
            pk_pop(lisp);
            pk_stack_push(lisp, acc.head);
        }
        iter = iter->cons.cdr;
    }
    
    PKAtom *result = acc.head;
    pk_pop(lisp);
    
    return result;
}

PKAtom *pk_atom_list_reduce(Pocket lisp, PKAtom *list, PKAtom *function, PKAtom *init) {
    PKAtom *reducer = init;
    PKAtom *iter = list;
    
    pk_push_nil(lisp);
    
    while (pk_atom_is_cons(iter)) {
        pk_stack_push(lisp, reducer);
        pk_stack_push(lisp, iter->cons.car);
        pk_stack_push(lisp, function);
        pk_funcall(lisp, PK_CALL_FUN, 2);
        reducer = pk_stack_head_pop(lisp);
        
        pk_pop(lisp);
        pk_stack_push(lisp, reducer);
        
        iter = iter->cons.cdr;
    }
    
    PKAtom *result = reducer;
    pk_pop(lisp);
    
    return result;
}

bool pk_atom_is_nil(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_NIL;
}

bool pk_atom_is_cons(PKAtom *atom) {
    return atom->header.type == PK_ATOMTY_CONS;
}

PKAtom *pk_atom_assert_nil(Pocket lisp, PKAtom *atom) {
    if (pk_atom_is_nil(atom)) {
        return atom;
    } else {
        PKStr ty = pk_ident_atomty(atom->header.type);
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("pk_atom_assert_nil: expected nil, got "));
        pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
        pk_error_writer(lisp);
        return atom;
    }
}

PKAtomCons *pk_atom_assert_cons(Pocket lisp, PKAtom *atom) {
    if (pk_atom_is_cons(atom)) {
        return (PKAtomCons *)atom;
    } else {
        PKStr ty = pk_ident_atomty(atom->header.type);
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("pk_atom_assert_cons: expected a cons, got "));
        pk_writer_string(lisp, (PKStr){.c = (char *)(ty.c), .length = (size_t)((int)ty.length)});
        pk_error_writer(lisp);
        return NULL;
    }
}
