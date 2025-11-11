#include <iostream>
#include <cstring>
#include <cassert>
#include <string>

#include "my_string.h"

void init_strings() {
    using namespace std;

    cout << "Init strings" << endl;
    const char *cinv = "Hello, world";
    char *cheap = (char*)malloc((13 + 1) * sizeof(char));
    // strcpy(cheap, cinv);
    char cmut[] = "Hello, world";
    cout << *cinv << endl;
    cinv = 0; //ok
    cout << *cheap << endl;
    cout << cmut << endl;

    delete cheap;
}

void work_strings() {
    char astr[] = "hello";
    char bstr[15];
    int alen = std::strlen(astr);
    assert(alen == 5);
    std::strcpy(bstr, astr);
    std::strcat(bstr, ", world!");
    int res = std::strcmp(astr, bstr);
    assert(res < 0);
}

void hw_string() {
    typedef my_string string;

    // string s = "Hello, world!";
    // string s1 = "Other text";
    // string scopy = s; // copy ctor
    // s1 = s; // copy assignment
}

void cstring();
void foo(const char* bstr);

void std_string() {
    using std::string;

    string astr = "hello";
    string bstr; bstr.reserve(15);
    int alen = astr.length();
    assert(alen == 5);
    bstr = astr;
    bstr += ", world!";
    int res = astr.compare(bstr);
    assert(res < 0);
    foo(bstr.c_str());
}

int main() {
    init_strings();
    work_strings();

    hw_string();

    cstring();
    std_string();

    return 0;
}
