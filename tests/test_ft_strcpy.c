#include "../libasm.h"
#include <assert.h>
#include <string.h>

void test_ftstrcpy(void)
{
    char dst[100];
    char *result;

    result = ft_strcpy(dst, "hello");

    assert(strcmp(dst,"hello") == 0);

    assert(result == dst);
}

static void test_strcpy_boundary(void)
{
    char dst[10];

    memset(dst, 'X', sizeof(dst));
    ft_strcpy(dst, "abc");
    assert(dst[3]== '\0');
    assert(strcmp(dst,"abc") == 0);
    for(size_t i = 4; i < sizeof(dst);i++)
    {
        assert(dst[i]== 'X');
    }
}
static void test_strcpy_empty(void)
{
    char dst[10];

    memset(dst, 'X', sizeof(dst));
    ft_strcpy(dst, "");

    assert(dst[0] == '\0');
    for(size_t i = 1; i < sizeof(dst);i++)
    {
        assert(dst[i]== 'X');
    }
    
}
static void test_strcpy_embedded_null(void)
{
    char src[] = "ab\0cd";
    char dst[10];

    memset(dst, 'X', sizeof(dst));
    ft_strcpy(dst, src);

    assert(dst[2] == '\0');
    assert(strcmp(dst, "ab") == 0);

    for (size_t i = 3; i < sizeof(dst); i++)
        assert(dst[i] == 'X');
}

static void test_strcpy_single_char(void)
{
    char dst[2] = {'X', 'X'};

    assert(ft_strcpy(dst, "a") == dst);
    assert(dst[0] == 'a');
    assert(dst[1] == '\0');
}

static void test_strcpy_special_chars(void)
{
    const char src[] = "a\n\tb\r";
    char dst[sizeof(src)];

    memset(dst, 'X', sizeof(dst));
    ft_strcpy(dst, src);

    assert(memcmp(dst, src, sizeof(src)) == 0);
}

static void test_strcpy_long_string(void)
{
    char src[10001];
    char dst[10001];

    memset(src, 'a', sizeof(src) - 1);
    src[sizeof(src) - 1] = '\0';

    memset(dst, 'X', sizeof(dst));

    assert(ft_strcpy(dst, src) == dst);
    assert(memcmp(dst, src, sizeof(src)) == 0);
}

static void test_strcpy_exact_capacity(void)
{
    char dst[6];

    memset(dst, 'X', sizeof(dst));

    assert(ft_strcpy(dst, "hello") == dst);
    assert(memcmp(dst, "hello", sizeof(dst)) == 0);
}

void test_strcpy(void)
{
    test_ftstrcpy();
    test_strcpy_boundary();
    test_strcpy_empty();
    test_strcpy_embedded_null();
    test_strcpy_single_char();
    test_strcpy_special_chars();
    test_strcpy_long_string();
    test_strcpy_exact_capacity();
}