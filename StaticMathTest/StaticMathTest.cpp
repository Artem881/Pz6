#include <iostream>
#include <clocale>
#include "../Math64Dll/Math64.h"

int main() {
    setlocale(LC_ALL, "Ukrainian");

    unsigned long long a, b, result;
    bool success;

    printf("=== СТАТИЧНЕ ЗАВАНТАЖЕННЯ DLL ===\n\n");

    a = 18446744073709551610ULL;
    b = 10;
    printf("1. Тест додавання (переповнення): %llu + %llu\n", a, b);
    success = SafeAdd(a, b, &result);
    if (success) {
        printf("   Результат: %llu (Помилка! Мало бути переповнення)\n", result);
    }
    else {
        printf("   Успiшно виявлено переповнення при додаваннi!\n");
    }

    a = 1000000000ULL;
    b = 5000000000ULL;
    printf("\n2. Тест множення (норма): %llu * %llu\n", a, b);
    success = SafeMul(a, b, &result);
    if (success) {
        printf("   Результат: %llu - OK\n", result);
    }
    else {
        printf("   Помилка: зафiксовано хибне переповнення.\n");
    }

    a = 50;
    b = 100;
    printf("\n3. Тест вiднiмання (негативний результат): %llu - %llu\n", a, b);
    success = SafeSub(a, b, &result);
    if (success) {
        printf("   Результат: %llu (Помилка! Число без знаку не може бути менше 0)\n", result);
    }
    else {
        printf("   Успiшно виявлено критичну помилку вiднiмання!\n");
    }

    return 0;
}