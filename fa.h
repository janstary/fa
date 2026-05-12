#define EXISTS (1)
#define ACCEPT '+'

struct fa {
	unsigned long t;
	unsigned char s;
	struct inst {
		unsigned char o;
		unsigned char s;
	} f[256][256];
	/* In this state, for this input byte,
	 * output byte o and transfer to state s.
	 * There are no instructions for the zero input byte:
	 * a nonzero o byte means this state exists;
	 * a nonzero s byte means this state accepts. */
};
