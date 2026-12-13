#include "../libasm.h"
#include <assert.h>
#include <string.h>

void test_strlen(void)
{
    assert(ft_strlen("hello") == 5);

    assert(ft_strlen("") == 0);   

    assert(ft_strlen("a") == 1); 

    assert(ft_strlen("a\0aa") == 1); 

    assert(ft_strlen("   ") == 3); 

    assert(ft_strlen("a\n\tb") == strlen("a\n\tb"));

    assert(ft_strlen("\xFF\x80") == strlen("\xFF\x80"));
    char long_str[10001];
    memset(long_str, 'a', sizeof(long_str) - 1);
    long_str[sizeof(long_str) - 1] = '\0';
    assert(ft_strlen(long_str) == 10000);
}