#include "../../../source-code/exceptions.h"

EXCEPTION_STACK();

enum exceptions { //must be non zero
	EXCEPTION_1 = 1,
	EXCEPTION_2,
	EXCEPTION_3,
};

void bad_function() {
	RAISE(EXCEPTION_1);
}

void worse_function() {
	RAISE(EXCEPTION_2);
}

void death() {
	RAISE(EXCEPTION_3);
}

int main(void) {
	INIT_EXCEPTIONS();

	TRY({
		bad_function();
	})

	TRY({
		printf("calling worse function\n");
		worse_function();
	})
	EXCEPT({
		printf("exception calling worse function: %d\n",errno);
	})

	death();
	return 0;
	CLEANUP_EXCEPTIONS();
}
