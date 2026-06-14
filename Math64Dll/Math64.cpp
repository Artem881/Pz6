#include "pch.h"         
#include "Math64.h"       
#include <climits>        

bool SafeAdd(unsigned long long a, unsigned long long b, unsigned long long* res) {
    if (ULLONG_MAX - a < b) {
        return false; 
    }
    if (res) *res = a + b;
    return true;
}

bool SafeSub(unsigned long long a, unsigned long long b, unsigned long long* res) {
    if (a < b) {
        return false; 
    }
    if (res) *res = a - b;
    return true;
}

bool SafeMul(unsigned long long a, unsigned long long b, unsigned long long* res) {
    if (a == 0 || b == 0) {
        if (res) *res = 0;
        return true;
    }
    if (ULLONG_MAX / a < b) {
        return false; 
    }
    if (res) *res = a * b;
    return true;
}

bool SafeDiv(unsigned long long a, unsigned long long b, unsigned long long* res) {
    if (b == 0) {
        return false;
    }
    if (res) *res = a / b;
    return true;
}