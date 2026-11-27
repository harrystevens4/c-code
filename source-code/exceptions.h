#ifndef _EXCEPTIONS_H
#define _EXCEPTIONS_H

#include <stddef.h>
#include <setjmp.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <string.h>

struct exception_stack {
	size_t top;
	jmp_buf stack[1024];
};

#define EXCEPTION_STACK() thread_local struct exception_stack _exception_stack = { .top = 0 }
#define INIT_EXCEPTIONS() do {\
	memset(&_exception_stack,0,sizeof(_exception_stack));\
} while (0)
#define CLEANUP_EXCEPTIONS() NULL

#define TRY(block)\
	_exception_stack.top++;\
	if ((errno = setjmp(_exception_stack.stack[_exception_stack.top-1])) == 0) block
#define EXCEPT(block) else block

//val MUST be non zero here
#define RAISE(val) do {\
	if (val == 0) {\
		fprintf(stderr,"exception value cannot be zero\n");\
		abort();\
	}\
	if (_exception_stack.top == 0) {\
		fprintf(stderr,"Uncaught exception in %s: %d\n",__func__,val);\
		abort();\
	} else {\
		_exception_stack.top--;\
		longjmp(_exception_stack.stack[_exception_stack.top],val);\
	}\
} while (0)

#endif
