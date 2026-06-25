#include <sys/random.h>

#include <errno.h>
#include <string.h>
#include <stdlib.h>
#include <stdio.h>

[[noreturn]] static void die(int error) {
	fprintf(stderr, "errno=%d\n%s\n",
		error,
		strerror(error));
	abort();
}

/*
Snippet showing how to obtain random bytes
on Linux as of v3.17
*/
int main([[maybe_unused]] int argc, [[maybe_unused]] char** argv) {
	char buffer[20] = {0};
	ssize_t r;

	r = getrandom(buffer, sizeof(buffer), 0);
	if (r == -1)
		/* error occured */
		die(errno);
	if (r != sizeof(buffer))
		/* not expected with urandom and <256 bytes requested */
		die(errno);
	return 0;
}

