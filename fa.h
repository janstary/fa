#define	ACCEPT 1
#define REJECT 2

struct fa {
	unsigned long t;
	unsigned char s;
	struct inst {
		unsigned char o;
		unsigned char s;
	} f[256];
};
