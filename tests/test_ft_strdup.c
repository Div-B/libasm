#include "../libasm.h"
#include <assert.h>
#include <string.h>
#include <stdlib.h>

static void compare_duplicate(const char *src)
{
    char *result = ft_strdup(src);

    assert(result != NULL);
    assert(result != src);
    assert(memcmp(result, src, strlen(src) + 1) == 0);

    free(result);
}

static void test_strdup_normal(void)
{
    compare_duplicate("hello");
}

static void test_strdup_empty(void)
{
    compare_duplicate("");
}

static void test_strdup_single_char(void)
{
    compare_duplicate("a");
}

static void test_strdup_embedded_null(void)
{
    compare_duplicate("ab\0cd");
}

static void test_strdup_special_chars(void)
{
    compare_duplicate("a\n\tb\r");
}

static void test_strdup_long_string(void)
{
    char src[10001];

    memset(src, 'a', sizeof(src) - 1);
    src[sizeof(src) - 1] = '\0';

    compare_duplicate(src);
}

static void test_strdup_independent_memory(void)
{
    char src[] = "hello";
    char *result = ft_strdup(src);

    assert(result != NULL);
    assert(result != src);

    result[0] = 'H';

    assert(strcmp(result, "Hello") == 0);
    assert(strcmp(src, "hello") == 0);

    src[1] = 'A';

    assert(strcmp(src, "hAllo") == 0);
    assert(strcmp(result, "Hello") == 0);

    free(result);
}

static void test_strdup_multiple_allocations(void)
{
    char *s1 = ft_strdup("hello");
    char *s2 = ft_strdup("hello");

    assert(s1 != NULL);
    assert(s2 != NULL);
    assert(s1 != s2);

    s1[0] = 'H';

    assert(strcmp(s1, "Hello") == 0);
    assert(strcmp(s2, "hello") == 0);

    free(s1);
    free(s2);
}

static void test_strdup_repeated_allocations(void)
{
    for (size_t i = 0; i < 1000; i++)
        compare_duplicate("allocation test");
}

void test_strdup(void)
{
    test_strdup_normal();
    test_strdup_empty();
    test_strdup_single_char();
    test_strdup_embedded_null();
    test_strdup_special_chars();
    test_strdup_long_string();
    test_strdup_independent_memory();
    test_strdup_multiple_allocations();
    test_strdup_repeated_allocations();
}