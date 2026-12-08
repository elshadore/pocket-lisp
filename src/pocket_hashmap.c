#include "pocket_internals.h"

#define PK_HASHMAP_INIT_CAPACITY (16)
#define PK_HASHMAP_LOAD_NUM (7)
#define PK_HASHMAP_LOAD_DEN (10)

PKHashmapSlot *pk_hashmap_alloc_slots(Pocket lisp, pk_u32 capacity) {
    PKHashmapSlot *e = (PKHashmapSlot *)pk_malloc(lisp, capacity * sizeof(PKHashmapSlot));
    memset(e, 0, capacity * sizeof(PKHashmapSlot));
    return e;
}

pk_u32 pk_hashmap_hash(PKHashmap *map, PKAtom *key) {
    return pk_atom_hash(key) & (map->capacity - 1);
}

void pk_hashmap_rehash(Pocket lisp, PKHashmap *map, pk_u32 new_capacity) {
    PKHashmapSlot *new_e = pk_hashmap_alloc_slots(lisp, new_capacity);

    PKHashmapSlot *old_e = map->e;
    pk_u32 old_capacity = map->capacity;

    map->e = new_e;
    map->capacity = new_capacity;
    map->count = 0;

    for (pk_u32 i = 0; i < old_capacity; ++i) {
        PKHashmapSlot slot = old_e[i];
        if (slot.state != PK_HASHMAP_SLOT_OCCUPIED) {
            continue;
        }
        pk_u32 index = pk_hashmap_hash(map, slot.key);
        while (map->e[index].state == PK_HASHMAP_SLOT_OCCUPIED) {
            index = (index + 1) & (new_capacity - 1);
        }
        map->e[index] = slot;
        map->count += 1;
    }

    pk_free(lisp, old_e, old_capacity * sizeof(PKHashmapSlot));
}

PKHashmapSlot *pk_hashmap_find(Pocket lisp, PKHashmap *map, PKAtom *key, pk_u32 *vacancy) {
    pk_u32 index = pk_hashmap_hash(map, key);
    pk_u32 first_vacancy = UINT32_MAX;

    for (pk_u32 i = 0; i < map->capacity; ++i) {
        PKHashmapSlot *slot = &map->e[index];
        switch (slot->state) {
            case PK_HASHMAP_SLOT_OCCUPIED: {
                if (pk_atom_eq(lisp, slot->key, key)) {
                    *vacancy = index;
                    return slot;
                }
                break;
            }
            case PK_HASHMAP_SLOT_DELETED: {
                if (first_vacancy == UINT32_MAX) {
                    first_vacancy = index;
                }
                break;
            }
            case PK_HASHMAP_SLOT_UNOCCUPIED: {
                if (first_vacancy == UINT32_MAX) {
                    *vacancy = index;
                } else {
                    *vacancy = first_vacancy;
                }
                return NULL;
            }
            default: break;
        }
        index = (index + 1) & (map->capacity - 1);
    }

    if (first_vacancy == UINT32_MAX) {
        *vacancy = 0;
    } else {
        *vacancy = first_vacancy;
    }
    return NULL;
}

PKAtom *pk_hashmap_insert(Pocket lisp, PKHashmap *map, PKAtom *key, PKAtom *value, PK_HASHMAP_INSERT type) {
    if (map->capacity == 0) {
        map->e = pk_hashmap_alloc_slots(lisp, PK_HASHMAP_INIT_CAPACITY);
        map->capacity = PK_HASHMAP_INIT_CAPACITY;
    }

    pk_u32 vacancy = 0;
    PKHashmapSlot *slot = pk_hashmap_find(lisp, map, key, &vacancy);
    if (slot != NULL) {
        PKAtom *old_value = slot->value;
        slot->value = value;
        return old_value;
    }

    if ((map->count + 1) * PK_HASHMAP_LOAD_DEN > (map->capacity * PK_HASHMAP_LOAD_NUM)) {
        pk_hashmap_rehash(lisp, map, pk_grow_capacity(lisp, map->capacity, PK_HASHMAP_INIT_CAPACITY));
        pk_u32 ignored = 0;
        slot = pk_hashmap_find(lisp, map, key, &ignored);
        if (slot != NULL) {
            if ((type == PK_HASHMAP_INSERT_UNIQUE) && (slot->state == PK_HASHMAP_SLOT_OCCUPIED)) {
                pk_errors(lisp, pk_str("table already has slot of this key"));
                return &PK_ATOM_UNDEFINED;
            }
            PKAtom *old_value = slot->value;
            slot->value = value;
            return old_value;
        }
        vacancy = ignored;
    }

    map->e[vacancy] = (PKHashmapSlot) {
        .key = key,
        .value = value,
        .state = PK_HASHMAP_SLOT_OCCUPIED,
    };
    map->count += 1;

    return &PK_ATOM_UNDEFINED;
}

PKAtom *pk_hashmap_get_str(Pocket lisp, PKHashmap *map, PKStr key) {
    (void)lisp;

    if (map->capacity == 0) {
        return &PK_ATOM_UNDEFINED;
    }

    pk_u32 index = pk_hash_djb2(key) & (map->capacity - 1);

    for (pk_u32 i = 0; i < map->capacity; ++i) {
        PKHashmapSlot *slot = &map->e[index];
        if (slot->state == PK_HASHMAP_SLOT_UNOCCUPIED) {
            return &PK_ATOM_UNDEFINED;
        }
        if ((slot->state == PK_HASHMAP_SLOT_OCCUPIED) && pk_atom_is_string(slot->key)) {
            if (pk_str_eq(slot->key->string.str, key)) {
                return slot->value;
            }
        }
        index = (index + 1) & (map->capacity - 1);
    }

    return &PK_ATOM_UNDEFINED;
}

PKAtom *pk_hashmap_get(Pocket lisp, PKHashmap *map, PKAtom *key) {
    if (map->capacity == 0) {
        return &PK_ATOM_UNDEFINED;
    }

    pk_u32 vacancy = 0;
    PKHashmapSlot *slot = pk_hashmap_find(lisp, map, key, &vacancy);
    if (slot == NULL) {
        return &PK_ATOM_UNDEFINED;
    } else {
        return slot->value;
    }
}

PKAtom *pk_hashmap_remove(Pocket lisp, PKHashmap *map, PKAtom *key) {
    if (map->capacity == 0) {
        return &PK_ATOM_UNDEFINED;
    }

    pk_u32 vacancy = 0;
    PKHashmapSlot *slot = pk_hashmap_find(lisp, map, key, &vacancy);
    if (slot == NULL) {
        return &PK_ATOM_UNDEFINED;
    }

    PKAtom *result = slot->value;

    *slot = (PKHashmapSlot) {
        .key = &PK_ATOM_UNDEFINED,
        .value = &PK_ATOM_UNDEFINED,
        .state = PK_HASHMAP_SLOT_DELETED,
    };
    map->count -= 1;

    return result;
}

void pk_hashmap_deinit(Pocket lisp, PKHashmap *map) {
    pk_free(lisp, map->e, map->capacity * sizeof(PKHashmapSlot));
    *map = PK_HASHMAP_EMPTY;
}

PKAtom *pk_hashmap_to_alist(Pocket lisp, PKHashmap *map) {
    PKAccum acc = pk_accum_new(lisp);

    for (pk_u32 i = 0; i < map->capacity; ++i) {
        PKHashmapSlot *slot = &map->e[i];
        if (slot->state == PK_HASHMAP_SLOT_OCCUPIED) {
            PKAtom *pair = (PKAtom *)pk_atom_cons(lisp, slot->key, slot->value);
            pk_accum_push(&acc, pair);
        }
    }

    return acc.head;
}

PKAtom *pk_hashmap_to_plist(Pocket lisp, PKHashmap *map) {
    PKAccum acc = pk_accum_new(lisp);

    for (pk_u32 i = 0; i < map->capacity; ++i) {
        PKHashmapSlot *slot = &map->e[i];
        if (slot->state == PK_HASHMAP_SLOT_OCCUPIED) {
            pk_accum_push(&acc, slot->key);
            pk_accum_push(&acc, slot->value);
        }
    }

    return acc.head;
}
