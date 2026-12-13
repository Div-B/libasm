#include "../libasm.h"
#include <assert.h>
#include <string.h>

static int sign(int value)
{
    return (value > 0) - (value < 0);
}

static void compare_strings(const char *s1, const char *s2)
{
    int expected = strcmp(s1, s2);
    int actual = ft_strcmp(s1, s2);

    assert(sign(actual) == sign(expected));
}

static void test_strcmp_equal(void)
{
    compare_strings("hello", "hello");
    compare_strings("a", "a");
    compare_strings("", "");
}

static void test_strcmp_different(void)
{
    compare_strings("abc", "abd");
    compare_strings("abd", "abc");
    compare_strings("abc", "xyz");
    compare_strings("xyz", "abc");
}

static void test_strcmp_empty(void)
{
    compare_strings("", "abc");
    compare_strings("abc", "");
}

static void test_strcmp_prefix(void)
{
    compare_strings("abc", "abcd");
    compare_strings("abcd", "abc");
    compare_strings("a", "ab");
    compare_strings("ab", "a");
}

static void test_strcmp_case_sensitive(void)
{
    compare_strings("A", "a");
    compare_strings("a", "A");
    compare_strings("Hello", "hello");
}

static void test_strcmp_embedded_null(void)
{
    compare_strings("ab\0cd", "ab\0xy");
    compare_strings("ab\0cd", "ab");
    compare_strings("ab\0cd", "abc");
}

static void test_strcmp_special_chars(void)
{
    compare_strings("\n", "\t");
    compare_strings("a\nb", "a\tb");
    compare_strings(" ", "\t");
}

static void test_strcmp_long_strings(void)
{
    char s1[10001];
    char s2[10001];

    memset(s1, 'a', sizeof(s1) - 1);
    memset(s2, 'a', sizeof(s2) - 1);

    s1[sizeof(s1) - 1] = '\0';
    s2[sizeof(s2) - 1] = '\0';

    compare_strings(s1, s2);

    s2[sizeof(s2) - 2] = 'b';

    compare_strings(s1, s2);
    compare_strings(s2, s1);
}

void test_strcmp(void)
{
    test_strcmp_equal();
    test_strcmp_different();
    test_strcmp_empty();
    test_strcmp_prefix();
    test_strcmp_case_sensitive();
    test_strcmp_embedded_null();
    test_strcmp_special_chars();
    test_strcmp_long_strings();
}