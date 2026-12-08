#include "pocket_internals.h"

void pk_frame_push(Pocket lisp, PKAtom *ident, PKAtom *cache, pk_u32 arity) {
    if (lisp->frames.count >= lisp->frames.capacity) {
        pk_u32 new_capacity = pk_grow_capacity(lisp, lisp->frames.capacity, 16);
        PKFrame *new_e = pk_realloc(lisp, lisp->frames.e, lisp->frames.capacity * sizeof(PKFrame), new_capacity * sizeof(PKFrame));
        lisp->frames.e = new_e;
        lisp->frames.capacity = new_capacity;
    }
    
    pk_u32 stack_offset = lisp->stack.count - arity;
    pk_u32 lets_offset = lisp->lets.count;
    
    lisp->current_frame.stack_length = lisp->stack.count;
    lisp->frames.e[lisp->frames.count++] = lisp->current_frame;

    lisp->current_frame = (PKFrame) {
        .stack_offset = stack_offset,
        .stack_length = 0,
        .let_offset = lets_offset,
        .mode = PK_FRAME_MODE_NORMAL,
        .ident = ident,
        .cache = cache,
        .jmp = NULL,
    };
}

void pk_frame_mode_set_protect(Pocket lisp) {
    lisp->current_frame.mode = PK_FRAME_MODE_PROTECT;
}

void pk_frame_mode_set_catch(Pocket lisp, PKAtomSymbol *symbol) {
    lisp->current_frame.mode = PK_FRAME_MODE_CATCH;
    lisp->current_frame.catch = (PKAtom *)symbol;
}

void pk_frame_unwind(Pocket lisp) {
    PKFrame unwind = lisp->frames.e[lisp->frames.count - 1];
    
    pk_u32 stack_count = lisp->current_frame.stack_offset;
    pk_u32 lets_unwind = lisp->lets.count - lisp->current_frame.let_offset;

    // TODO: this is kinda hacky but this is the way we have implemented it sooo....
    pk_writer_reset(lisp);
    pk_hashmap_deinit(lisp, &lisp->cloner);
    
    pk_env_let_unwind(lisp, lets_unwind);
    
    lisp->stack.count = stack_count;
    lisp->frames.count -= 1;
    lisp->current_frame = unwind;
    lisp->current_frame.stack_length = 0;
}

void pk_frame_unwindn(Pocket lisp, pk_u32 n) {
    for (pk_u32 i = 0; i < n; ++i) {
        (void)i;
        pk_frame_unwind(lisp);
    }
}

void pk_frame_clear(Pocket lisp) {
    lisp->stack.count = lisp->current_frame.stack_offset;
}

void pk_frame_return(Pocket lisp) {
    PKAtom *result = pk_stack_head(lisp);
    pk_frame_unwind(lisp);
    pk_stack_head_set_unchecked(lisp, result);
}

void pk_frame_return_atom(Pocket lisp, PKAtom *result) {
    pk_frame_unwind(lisp);
    pk_stack_push(lisp, result);
}
    
void pk_frame_return_push(Pocket lisp) {
    PKAtom *result = pk_stack_head(lisp);
    pk_frame_return_atom(lisp, result);
}

pk_u32 pk_frame_length(Pocket lisp) {
    return lisp->stack.count - lisp->current_frame.stack_offset;
}
