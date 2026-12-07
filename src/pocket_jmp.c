#include "pocket_internals.h"

bool pk_jmp_is_frame_match(PKFrame *frame, PKAtom *type) {
    if (frame->mode == PK_FRAME_MODE_PROTECT) {
        return true;
    }
    if ((frame->mode == PK_FRAME_MODE_CATCH) && (frame->catch == type)) {
        return true;
    }
    return false;
}

void pk_jmp_leave(Pocket lisp) {
    lisp->current_frame.jmp = NULL;
}

void pk_jmp_enter(Pocket lisp, PKJmp *jmp) {
    lisp->current_frame.jmp = jmp;
}

void pk_jmp_trigger(Pocket lisp, PKAtom *type, PKAtom *value) {
    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.throw_type, type);
    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.throw_value, value);

    for (pk_u32 i = 0; i < lisp->frames.count; ++i) {
        pk_u32 index = lisp->frames.count - i - 1;
        if (pk_jmp_is_frame_match(&lisp->frames.e[index], type)) {
            pk_frame_unwindn(lisp, i + 1);
            PKJmp *jmp = lisp->current_frame.jmp;
            lisp->current_frame.jmp = NULL;

            // TODO: this can potentially cause a crash.
            // We need to make sure we have space on the stack (+1)
            // Before funcalling
            pk_stack_push(lisp, pk_env_fetch_or_nil(lisp, PK_ENV_VAR, lisp->cache.throw_value));
            // pk_stack_head_set_unchecked(lisp, lisp->throw_value);
            
            longjmp(jmp->buf, 1);
            return;
        }
    }

    if (type == (PKAtom *)lisp->cache.error) {
        fprintf(stderr, "FATAL ERROR: unprotected stack");
        abort();
    } else {
        pk_writer_reset(lisp);
        pk_writer_string(lisp, pk_str("failed to catch throw: "));
        pk_writer_atom_with_error_rules(lisp, type);
        pk_error_writer(lisp);
    }
}
