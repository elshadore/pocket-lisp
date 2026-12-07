#include "pocket_internals.h"

void pk_atom_mark(PKAtom *atom) {
    atom->header.flags |= PK_ATOMFLAG_MARKED;
}

void pk_atom_unmark(PKAtom *atom) {
    atom->header.flags &= ~PK_ATOMFLAG_MARKED;
}

bool pk_atom_is_marked(PKAtom *atom) {
    return (atom->header.flags & PK_ATOMFLAG_MARKED) != 0;
}

bool pk_atom_is_immortal(PKAtom *atom) {
    return (atom->header.flags & PK_ATOMFLAG_IMMORTAL) != 0;
}

void pk_gc_mark_hashmap(Pocket lisp, PKHashmap *map) {
    for (pk_u32 i = 0; i < map->capacity; ++i) {
        PKHashmapSlot *slot = &map->e[i];
        if (slot->state == PK_HASHMAP_SLOT_OCCUPIED) {
            pk_gc_mark(lisp, slot->key);
            pk_gc_mark(lisp, slot->value);
        }
    }
}

void pk_gc_mark_atoms(Pocket lisp, PKAtoms atoms) {
    for (pk_u32 i = 0; i < atoms.length; ++i) {
        pk_gc_mark(lisp, atoms.e[i]);
    }
}

void pk_gc_mark(Pocket lisp, PKAtom *atom) {
    (void)lisp;

    if (atom == NULL) {
        return;
    }

    if (pk_atom_is_marked(atom)) {
        return;
    }

    pk_atom_mark(atom);
    
    switch (atom->header.type) {
        case PK_ATOMTY_CONS: {
            PKAtomCons *cons = (PKAtomCons *)atom;
            pk_gc_mark(lisp, cons->car);
            pk_gc_mark(lisp, cons->cdr);
            break;
        }
        case PK_ATOMTY_SYMBOL: {
            PKAtomSymbol *symbol = (PKAtomSymbol *)atom;
            pk_gc_mark(lisp, (PKAtom *)symbol->name);
            pk_gc_mark(lisp, (PKAtom *)symbol->var);
            pk_gc_mark(lisp, (PKAtom *)symbol->fun);
            pk_gc_mark_hashmap(lisp, &symbol->props);
            break;
        }
        case PK_ATOMTY_STRING: {
            PKAtomString *string = (PKAtomString *)atom;
            if (string->master != NULL) {
                pk_gc_mark(lisp, (PKAtom *)string->master);
            }
            break;
        }
        case PK_ATOMTY_BLOB: {
            PKAtomBlob *blob = (PKAtomBlob *)atom;
            if (blob->master != NULL) {
                pk_gc_mark(lisp, (PKAtom *)blob->master);
            }
            break;
        }
        case PK_ATOMTY_CFUN: {
            pk_gc_mark_hashmap(lisp, &atom->cfun.props);
            break;
        }
        case PK_ATOMTY_CMACRO: {
            pk_gc_mark_hashmap(lisp, &atom->cmacro.props);
            break;
        }
        case PK_ATOMTY_LFUN: {
            pk_gc_mark_atoms(lisp, atom->lfun.atoms);
            pk_gc_mark_hashmap(lisp, &atom->lfun.props);
            break;
        }
        case PK_ATOMTY_LMACRO: {
            pk_gc_mark_atoms(lisp, atom->lmacro.atoms);
            pk_gc_mark_hashmap(lisp, &atom->lmacro.props);
            break;
        }
        case PK_ATOMTY_ARRAY: {
            pk_gc_mark_atoms(lisp, pk_array_slice(&atom->array.atoms));
            break;
        }
        case PK_ATOMTY_OBJECT: {
            PKAtomObject *object = (PKAtomObject *)atom;
            if (object->type == PK_OBJECTTY_REFERENCE) {
                pk_gc_mark(lisp, (PKAtom *)object->as.reference);
            } else {
                pk_gc_mark(lisp, (PKAtom *)object->as.type);
            }
            pk_gc_mark_hashmap(lisp, &object->props);
            break;
        }
        default: break;
    }
}

bool pk_gc_set_enable(Pocket lisp, bool enabled) {
    bool old = lisp->gc.enabled;
    lisp->gc.enabled = enabled;
    return old;
}

PK_GC pk_gc_mode_set(Pocket lisp, PK_GC mode) {
    PK_GC old = pk_gc_mode(lisp);
    switch (mode) {
        case PK_GC_OFF: {
            pk_env_set(lisp, PK_ENV_VAR, lisp->cache.gc_mode, &PK_ATOM_NIL);
            break;
        }
        case PK_GC_AUTO: {
            pk_env_set(lisp, PK_ENV_VAR, lisp->cache.gc_mode, &PK_ATOM_NIL);
            break;
        }
        case PK_GC_MANUAL: {
            pk_env_set(lisp, PK_ENV_VAR, lisp->cache.gc_mode, &PK_ATOM_NIL);
            break;
        }
        default: break;
    }
    return old;
}

PK_GC pk_gc_mode(Pocket lisp) {
    PKAtom *result = pk_env_fetch_or_nil(lisp, PK_ENV_VAR, lisp->cache.gc_mode);
    if (pk_atom_is_nil(result)) {
        return PK_GC_OFF;
    } else if (!pk_atom_is_symbol(result)) {
        return PK_GC_OFF;
    } else if (result == (PKAtom *)lisp->cache.manual) {
        return PK_GC_MANUAL;
    } else if (result == (PKAtom *)lisp->cache.sym_auto) {
        return PK_GC_AUTO;
    } else {
        return PK_GC_AUTO;
    }
}

bool pk_atom_needs_free(PKAtom *atom) {
    return (atom->header.type != PK_ATOMTY_FREE) && !pk_atom_is_immortal(atom) && !pk_atom_is_marked(atom);
}

void pk_gc_collect_internal(Pocket lisp, PK_GC mode) {
    if (!lisp->gc.enabled) {
        return;
    }
    PK_GC set_mode = pk_gc_mode(lisp);
    if (set_mode == PK_GC_OFF) {
        return;
    }
    if ((set_mode == PK_GC_MANUAL) && (mode == PK_GC_AUTO)) {
        return;
    }
    if (set_mode == PK_GC_AUTO) {
        lisp->gc.auto_collections += 1;
    } else {
        lisp->gc.manual_collections += 1;
    }
    
    // Mark
    for (pk_u32 i = 0; i < lisp->stack.count; ++i) {
        pk_gc_mark(lisp, (PKAtom *)lisp->stack.e[i]);
    }

    pk_gc_mark(lisp, (PKAtom *)lisp->current_frame.function);
    pk_gc_mark(lisp, (PKAtom *)lisp->current_frame.catch);
    for (pk_u32 i = 0; i < lisp->frames.count; ++i) {
        pk_gc_mark(lisp, (PKAtom *)lisp->frames.e[i].function);
        pk_gc_mark(lisp, (PKAtom *)lisp->frames.e[i].catch);
    }

    for (pk_u32 i = 0; i < lisp->lets.count; ++i) {
        PKLet let = lisp->lets.e[i];
        pk_gc_mark(lisp, (PKAtom *)let.symbol);
        pk_gc_mark(lisp, (PKAtom *)let.restore);
        if (let.object != NULL) {
            pk_gc_mark(lisp, (PKAtom *)let.object);
        }
    }

    pk_gc_mark_hashmap(lisp, &lisp->symbolizer);
    pk_gc_mark_hashmap(lisp, &lisp->keywordizer);

    // Sweep
    for (PKPool *pool = lisp->pool; pool; pool = pool->next) {
        for (pk_u32 i = 0; i < PK_POOL_MAX; ++i) {
            PKAtom *atom = &pool->e[i];
            if (pk_atom_needs_free(atom)) {
                pk_atom_free(lisp, atom);
                lisp->gc.atoms_collected += 1;
            }
            pk_atom_unmark(atom);
        }
    }
}
    
void pk_gc_collect(Pocket lisp) {
    pk_gc_collect_internal(lisp, PK_GC_MANUAL);
}
