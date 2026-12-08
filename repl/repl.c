#include "../include/pocket.h"
#include "repl.h"
#include <stdlib.h>
#include <stdio.h>

void *repl_alloc(void *user_env, void *ptr, size_t old_size, size_t new_size) {
    (void)user_env;
    if (new_size == 0) {
        free(ptr);
        return NULL;
    } else if (old_size == 0) {
        return malloc(new_size);
    } else {
        return realloc(ptr, new_size);   
    }
}

typedef struct Repl_ {
    int argc;
    char **argv;
} Repl;

void run_repl(void *user_closure, Pocket lisp) {
    Repl *repl = (Repl *)user_closure;

    {
        for (int i = 0; i < repl->argc; ++i) {
            pk_push_stringc(lisp, repl->argv[i]);
        }
        if (repl->argc == 0) {
            pk_push_nil(lisp);
        } else {
            pk_list(lisp, -repl->argc, -1);
        }
    }

    pk_push_symbol(lisp, pk_str("args"));
    pk_set(lisp, PK_ENV_VAR, -1, -2);
    pk_popn(lisp, (pk_u32)repl->argc + 3);

    pk_push_string(lisp, pk_str(REPL_CODE));
    pk_parse(lisp, -1, PK_MODE_EXPRLIST);
    (void)pk_eval(lisp, -1, PK_MODE_EXPRLIST);
}

int main(int argc, char **argv) {
    Pocket lisp = pk_init(NULL, repl_alloc);
    if (lisp == NULL) {
        fprintf(stderr, "lisp failed to init");
        return 1;
    }
    
    Repl repl = (Repl) {
        .argc = argc,
        .argv = argv,
    };
    
    if (pk_protect(lisp, &repl, run_repl, 0) == PK_YIELDED) {
        pk_print(lisp, -1);
        pk_deinit(lisp);
        return 1;
    } else {
        pk_deinit(lisp);
        return 0;
    }
}
