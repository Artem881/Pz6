#pragma once

#ifdef MATH64_EXPORTS
#define MATH64API extern "C" __declspec(dllexport)
#else
#define MATH64API extern "C" __declspec(dllimport)
#endif

MATH64API bool SafeAdd(unsigned long long a, unsigned long long b, unsigned long long* res);

MATH64API bool SafeSub(unsigned long long a, unsigned long long b, unsigned long long* res);

MATH64API bool SafeMul(unsigned long long a, unsigned long long b, unsigned long long* res);

MATH64API bool SafeDiv(unsigned long long a, unsigned long long b, unsigned long long* res);