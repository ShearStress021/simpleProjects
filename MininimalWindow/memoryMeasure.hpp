#pragma once

#include <Windows.h>
#include <intrin.h>
#include <iostream>

inline float constexpr BytesToKB(size_t x) {return x/ 1024.f;}
inline float constexpr BytesToMB(size_t x) {return BytesToKB(x) / 1024.f;}

inline void printStackMem(){
	NT_TIB * tib = (NT_TIB *) NtCurrentTeb();
	void *stackBase = tib->StackBase;
	void *stackLimit = tib->StackLimit;

	void * currentStackPtr = __builtin_return_address(0);


	SIZE_T used  = (SIZE_T)stackBase - SIZE_T(currentStackPtr);
	SIZE_T total = (SIZE_T)stackBase - SIZE_T(stackLimit);

	std::cout << "Stack used: " << BytesToMB(used) << "\n";

}
