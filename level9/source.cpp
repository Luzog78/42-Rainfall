#include <cstring>
#include <unistd.h>


/*
 * Total object size = 0x6c (108 bytes):
 *   +0x00 .. +0x03 (4 bytes):   vptr (set to 0x8048848 in N::N)
 *   +0x04 .. +0x67 (100 bytes): annotation[100]
 *   +0x68 .. +0x6b (4 bytes):   int val
 */
class N {
public:
	char annotation[100]; // offset +0x04
	int val;              // offset +0x68 (104 bytes after vptr)

	N(int x) {
		val = x;
	}

	void setAnnotation(char *s) {
		return memcpy(annotation, s, strlen(s)); // Unbounded copy past annotation[100]
	}

	virtual int operator+(N &other) {
		return this->val + other.val;
	}

	virtual int operator-(N &other) {
		return this->val - other.val;
	}
};


int main(int argc, char **argv) {
	if (argc <= 1) {
		_exit(1);
	}

	N *first = new N(5);
	N *second = new N(6);

	first->setAnnotation(argv[1]);

	return second->operator+(*first);
}
