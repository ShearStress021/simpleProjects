#include <stdio.h>
#include <unistd.h>


int parse_int(char *input_int){
	int result = 0;
	char *curr = input_int;

	while(*curr >= '0' && *curr <= '9'){
		result = result * 10  +  (*curr - '0');
		curr++;
	}
	return result;
}


int main(int argc, char* argv[]){
	printf("argc: %d, argv[0]: %s, argv[1]: %s\n", argc, argv[0], argv[1]);
	if(argc != 2){
		printf("Usage: sleep NUMBER\nPause for NUMBER of seconds\n");
		return 1;
	}

	char *rawSeconds = argv[1];

	int res = parse_int(rawSeconds);
	printf("Number is: %d\n", res);
	sleep(res);
	return 0;
}


void exit(long code){
	
}

__attribute__((naked)) void _start(){

	__asm__ __volatile__(
			"xor %ebp, %ebp\n"
			"mov (%rsp), %rdi\n"
			"lea 8(%rsp), %rsi\n"
			"and $-16, %rsp\n"
			"call main\n"

			"mov %rax, %rdi\n"
			"call exit\n"

			);

}
