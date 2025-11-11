#include <cstring>
#include <cassert>

void foo(const char* bstr) {}

void cstring() {
    char astr[] = "hello";
    char bstr[15];
    int alen = std::strlen(astr);
    assert(alen == 5);
    std::strcpy(bstr, astr);
    std::strcat(bstr, ", world!");
    int res = std::strcmp(astr, bstr);
    assert(res < 0);
    foo(bstr);
}
