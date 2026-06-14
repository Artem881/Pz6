#include <windows.h>
#include <stdio.h>
#include <clocale>

typedef bool (*PFN_SAFE_OP)(unsigned long long, unsigned long long, unsigned long long*);

int main(int argc, char* argv[]) {
    setlocale(LC_ALL, "Ukrainian");

    printf("=== ДИНАМIЧНЕ ЗАВАНТАЖЕННЯ DLL ===\n\n");

    HMODULE hDll = LoadLibraryA("Math64Dll.dll");

    if (hDll == NULL) {
        printf("Помилка завантаження Math64Dll.dll! Перевiрте наявнiсть файлу в папцi програми.\n");
        return 1;
    }

    PFN_SAFE_OP DynamicAdd = (PFN_SAFE_OP)GetProcAddress(hDll, "SafeAdd");
    PFN_SAFE_OP DynamicSub = (PFN_SAFE_OP)GetProcAddress(hDll, "SafeSub");
    PFN_SAFE_OP DynamicMul = (PFN_SAFE_OP)GetProcAddress(hDll, "SafeMul");
    PFN_SAFE_OP DynamicDiv = (PFN_SAFE_OP)GetProcAddress(hDll, "SafeDiv");

    if (DynamicAdd && DynamicSub && DynamicMul && DynamicDiv) {
        unsigned long long x, y, res;
        bool status;

        x = 500000000000ULL;
        y = 300000000000ULL;
        status = DynamicAdd(x, y, &res);
        if (status) {
            printf("SafeAdd: %llu + %llu = %llu - OK\n", x, y, res);
        }

        x = 1844674407370955161ULL;
        y = 10;
        printf("\nСпроба множення з переповненням: %llu * %llu\n", x, y);
        status = DynamicMul(x, y, &res);
        if (!status) {
            printf("SafeMul: Виявлено критичне переповнення! Операцiю скасовано. - OK\n");
        }
        else {
            printf("SafeMul: Пропущено переповнення, результат: %llu (Помилка!)\n", res);
        }

        x = 450000ULL;
        y = 0;
        printf("\nСпроба дiлення на нуль: %llu / %llu\n", x, y);
        status = DynamicDiv(x, y, &res);
        if (!status) {
            printf("SafeDiv: Спроба дiлення на 0 заблокована! - OK\n");
        }
        else {
            printf("SafeDiv: Результат дiлення на 0: %llu (Помилка!)\n", res);
        }

    }
    else {
        printf("Помилка: Не вдалося знайти адреси експортованих функцiй у файлi DLL.\n");
    }

    FreeLibrary(hDll);

    printf("\nБiблiотеку успiшно вивантажено з пам'ятi комп'ютера.\n");
    return 0;
}