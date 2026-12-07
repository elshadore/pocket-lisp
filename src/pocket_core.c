#include "pocket_internals.h"

void pk_init_cache(Pocket lisp) {
    PKCache *c = &lisp->cache;
    c->user = pk_atom_symbol(lisp, pk_str("user"));
    c->fastcall = pk_atom_symbol(lisp, pk_str("fastcall"));
    c->lambda = pk_atom_symbol(lisp, pk_str("lambda"));
    c->macro = pk_atom_symbol(lisp, pk_str("macro"));
    c->defvar = pk_atom_symbol(lisp, pk_str("defvar"));
    c->defun = pk_atom_symbol(lisp, pk_str("defun"));
    c->defmacro = pk_atom_symbol(lisp, pk_str("defmacro"));
    c->progn = pk_atom_symbol(lisp, pk_str("progn"));
    c->sym_if = pk_atom_symbol(lisp, pk_str("if"));
    c->sym_while = pk_atom_symbol(lisp, pk_str("while"));
    c->sym_and = pk_atom_symbol(lisp, pk_str("and"));
    c->sym_or = pk_atom_symbol(lisp, pk_str("or"));
    c->error = pk_atom_symbol(lisp, pk_str("error"));
    c->error_trace = pk_atom_symbol(lisp, pk_str("*error-trace*"));
    c->throw = pk_atom_symbol(lisp, pk_str("throw"));
    c->throw_type = pk_atom_symbol(lisp, pk_str("throw-type"));
    c->throw_value = pk_atom_symbol(lisp, pk_str("throw-value"));
    c->var = pk_atom_symbol(lisp, pk_str("var"));
    c->fvar = pk_atom_symbol(lisp, pk_str("fvar"));
    c->setq = pk_atom_symbol(lisp, pk_str("setq"));
    c->fsetq = pk_atom_symbol(lisp, pk_str("fsetq"));
    c->let = pk_atom_symbol(lisp, pk_str("let"));
    c->let_star = pk_atom_symbol(lisp, pk_str("let*"));
    c->let_environment = pk_atom_symbol(lisp, pk_str("let-environment"));
    c->protect = pk_atom_symbol(lisp, pk_str("protect"));
    c->unwind_protect = pk_atom_symbol(lisp, pk_str("unwind-protect"));
    c->flet = pk_atom_symbol(lisp, pk_str("flet"));
    c->flet_star = pk_atom_symbol(lisp, pk_str("flet*"));
    c->block = pk_atom_symbol(lisp, pk_str("block"));
    c->apply = pk_atom_symbol(lisp, pk_str("apply"));
    c->macro_apply = pk_atom_symbol(lisp, pk_str("macro-apply"));
    c->quote = pk_atom_symbol(lisp, pk_str("quote"));
    c->quasiquote = pk_atom_symbol(lisp, pk_str("quasiquote"));
    c->unquote = pk_atom_symbol(lisp, pk_str("unquote"));
    c->unquote_splice = pk_atom_symbol(lisp, pk_str("unquote-splice"));
    c->string_substitute = pk_atom_symbol(lisp, pk_str("string-substitute"));
    c->decimal = pk_atom_symbol(lisp, pk_str("decimal"));
    c->octal = pk_atom_symbol(lisp, pk_str("octal"));
    c->hexadecimal = pk_atom_symbol(lisp, pk_str("hexadecimal"));
    c->binary = pk_atom_symbol(lisp, pk_str("binary"));
    c->number_print_style = pk_atom_symbol(lisp, pk_str("*number-print-style*"));
    c->pretty_printing = pk_atom_symbol(lisp, pk_str("*pretty-printing*"));
    c->gc_mode = pk_atom_symbol(lisp, pk_str("*gc-mode*"));
    c->sym_auto = pk_atom_symbol(lisp, pk_str("auto"));
    c->manual = pk_atom_symbol(lisp, pk_str("manual"));
    c->kw_opt = pk_atom_keyword(lisp, pk_str("opt"));
    c->kw_optional = pk_atom_keyword(lisp, pk_str("optional"));
    c->kw_rest = pk_atom_keyword(lisp, pk_str("rest"));
    c->kw_doc = pk_atom_keyword(lisp, pk_str("doc"));
    c->kw_macro = pk_atom_keyword(lisp, pk_str("macro"));
    c->special_form_marker = pk_atom_symbol(lisp, pk_str("Special-Form-Marker"));

    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.error_trace, &PK_ATOM_TRUE);
    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.pretty_printing, &PK_ATOM_TRUE);
    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.number_print_style, (PKAtom *)c->decimal);
    pk_env_set(lisp, PK_ENV_VAR, lisp->cache.gc_mode, (PKAtom *)c->sym_auto);
}

Pocket pk_init(void *user_env) {
    // NOTE: we have to do this because uhhh idk something about setjmp/longjmp clobbering register variables.
    struct PocketLispMachine_ *volatile lisp = (struct PocketLispMachine_ *)malloc(sizeof(PocketLispMachine));
    if (lisp == NULL) {
        return NULL;
    }

    *lisp = POCKET_LISP_MACHINE_EMPTY;
    lisp->user_env = user_env;

    pk_init_cache(lisp);

    PKJmp jmp;
    pk_jmp_enter(lisp, &jmp);

    if (setjmp(jmp.buf) != 0) {
        pk_jmp_leave(lisp);
        pk_deinit(lisp);
        return NULL;
    }

    pk_std_load(lisp);

    pk_jmp_leave(lisp);

    // NOTE: When creating the LISP we have gc disabled, we then enable it after init and do a gc collect.
    lisp->gc.enabled = true;
    pk_gc_collect_internal(lisp, PK_GC_AUTO);

    return lisp;
}

void pk_deinit(Pocket lisp) {
    if (lisp == NULL) {
        return;
    }

    pk_throw_clear(lisp);
    pk_writer_destroy(lisp);
    pk_array_deinit(lisp, &lisp->stack);
    pk_free(lisp, lisp->frames.e);
    lisp->frames = PK_FRAMES_EMPTY;
    pk_free(lisp, lisp->lets.e);
    lisp->lets = PK_LETS_EMPTY;
    pk_hashmap_deinit(lisp, &lisp->symbolizer);
    pk_hashmap_deinit(lisp, &lisp->keywordizer);
    
    pk_gc_collect_internal(lisp, PK_GC_AUTO);

    #ifdef PK_CFLAG_DEBUG
    pk_debug_deinit(lisp);
    #endif

    {
        PKPool *iter = lisp->pool;
        while (iter != NULL) {
            PKPool *pool = iter;
            iter = iter->next;
            pk_free(lisp, pool);
        }
    }

    *lisp = POCKET_LISP_MACHINE_EMPTY;

    pk_free(lisp, lisp);
}

void *pk_user_env(Pocket lisp) {
    return lisp->user_env;
}
