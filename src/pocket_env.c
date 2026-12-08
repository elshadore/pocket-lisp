#include "pocket_internals.h"

PKAtom *pk_env_fetch_raw(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol) {
    (void)lisp;
    if (env == PK_ENV_VAR) {
        return symbol->var;
    } else {
        return symbol->fun;
    }
}
    
PKAtom *pk_env_fetch_or(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol, PKAtom *or) {
    PKAtom *result = pk_env_fetch_raw(lisp, env, symbol);
    if (pk_atom_is_undefined(result)) {
        return or;
    } else {
        return result;
    }
}

PKAtom *pk_env_fetch_or_nil(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol) {
    return pk_env_fetch_or(lisp, env, symbol, &PK_ATOM_NIL);
}

PKAtom *pk_env_fetch_or_undefined(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol) {
    // NOTE: please don't ask.
    return pk_env_fetch_raw(lisp, env, symbol);
}

bool pk_env_fetch_or_is_true(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol) {
    PKAtom *result = pk_env_fetch_raw(lisp, env, symbol);
    switch (result->header.type) {
        case PK_ATOMTY_UNDEFINED: return false;
        case PK_ATOMTY_NIL: return false;
        default: return true;
    }
}

PKAtom *pk_env_fetch(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol) {
    PKAtom *result = pk_env_fetch_or_undefined(lisp, env, symbol);
    if (pk_atom_is_undefined(result)) {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("symbol is undefined: "));
        pk_writer_atom_with_error_rules(lisp, (PKAtom *)symbol);
        pk_error_writer(lisp);
        return &PK_ATOM_NIL;
    }
    return result;
}
    
PKAtom *pk_env_set(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol, PKAtom *value) {
    (void)lisp;

    PKAtom *temp = &PK_ATOM_UNDEFINED;

    switch (env) {
        case PK_ENV_VAR: {
            temp = symbol->var;
            symbol->var = value;
            break;
        }
        case PK_ENV_FUN: {
            temp = symbol->fun;
            symbol->fun = value;
            break;
        }
        default: break;
    }

    return temp;
}

PKAtom *pk_env_let(Pocket lisp, PK_ENV env, PKAtomSymbol *symbol, PKAtom *value, PKAtomObject *object) {
    if (lisp->lets.count >= lisp->lets.capacity) {
        pk_u32 new_capacity = pk_grow_capacity(lisp, lisp->lets.capacity, 32);
        PKLet *new_e = pk_realloc(lisp, lisp->lets.e, lisp->lets.capacity * sizeof(PKLet), new_capacity * sizeof(PKLet));
        lisp->lets.e = new_e;
        lisp->lets.capacity = new_capacity;
    }

    PKAtom *restore = pk_env_set(lisp, env, symbol, value);

    lisp->lets.e[lisp->lets.count++] = (PKLet) {
        .env = env,
        .symbol = symbol,
        .restore = restore,
        .object = object,
    };

    return restore;
}

void pk_env_let_object(Pocket lisp, PK_ENV env, PKAtom *object) {
    if (pk_atom_is_nil(object)) {
        return;
    }

    PKAtomObject *aobj = pk_atom_assert_object(lisp, object);

    for (pk_u32 i = 0; i < aobj->props.capacity; ++i) {
        PKHashmapSlot *slot = &aobj->props.e[i];
        if (slot->state != PK_HASHMAP_SLOT_OCCUPIED) {
            continue;
        }
        if (pk_atom_is_symbol(slot->key)) {
            (void)pk_env_let(lisp, env, (PKAtomSymbol *)slot->key, slot->value, aobj);
        }
    }
}

void pk_env_let_unwind(Pocket lisp, pk_u32 n) {
    for (pk_u32 i = 0; i < n; ++i) {
        pk_u32 index = lisp->lets.count - i - 1;
        PKLet unwind = lisp->lets.e[index];
        PKAtom *result = pk_env_set(lisp, unwind.env, unwind.symbol, unwind.restore);
        if (unwind.object != NULL) {
            (void)pk_atom_object_put(lisp, unwind.object, (PKAtom *)unwind.symbol, result);
        }
    }
    lisp->lets.count -= n;
}

PKAtom *pk_env_alist(Pocket lisp, PK_ENV env) {
    PKAccum acc = pk_accum_new(lisp);
    
    for (PKPool *iter = lisp->pool; iter != NULL; iter = iter->next) {
        for (pk_u32 i = 0; i < PK_POOL_MAX; ++i) {
            PKAtom *symbol = &iter->e[i];
            if (!pk_atom_is_symbol(symbol)) {
                continue;
            }
            
            PKAtom *value = pk_env_fetch_or_undefined(lisp, env, (PKAtomSymbol *)symbol);
            if (pk_atom_is_undefined(value)) {
                continue;
            }
            
            PKAtom *pair = (PKAtom *)pk_atom_cons(lisp, symbol, value);
            pk_accum_push(&acc, pair);
        }
    }
    
    return acc.head;
}

