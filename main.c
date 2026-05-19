#include "libasm.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    char *s = "hello";
    char dst1[100];
    char dst2[100];

    printf("real strlen: %zu\n", strlen(s));
    printf("ft_strlen:   %zu\n", ft_strlen(s));

    strcpy(dst1, "hello");
    ft_strcpy(dst2, "hello");

    printf("real strcpy: %s\n", dst1);
    printf("ft_strcpy:   %s\n", dst2);

    printf("return test: %p == %p\n", dst2, ft_strcpy(dst2, "abc"));
    return 0;
}