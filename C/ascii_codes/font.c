#include <stdio.h>

static const char *font[][2] = {
	{"█▀█",
	 "█▄█"},

	{"▀█ ",
	 "▄█▄"},

	{"▀▀█",
	 "██▄"},

	{"▀▀█",
	 "▄██"},

	{"█ █",
	 " ▀█"},

	{"█▀▀",
	 "▄▄█"},

	{"█▀▀",
	 "█▄█"},

	{"▀▀█",
	 " █ "},

	{"█▀█",
	 "███"},

	{"█▀█",
	 "▀▀█"},

	{"▀▄▀",
	 "▀ ▀"},

	{"   ",
	 "   "},
};

enum Number {
	NUM_0 ,
	NUM_1,
	NUM_2,
	NUM_3,
	NUM_4,
	NUM_5,
	NUM_6,
	NUM_7,
	NUM_8,
	NUM_9,
	NUM_PERCENT,
	NUM_NONE,

};


void printNumber(int i){
	printf("%s", font[i][0]);
	printf("\e[1B\e[3D");
	printf("%s", font[i][1]);
	printf("\e[1A\e[1C");
	printf("\n\n");
}

int main(){
	printNumber(NUM_PERCENT);
	
}
