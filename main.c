#include "libasm.h"
#include <stdio.h>
#include <string.h>

int main(void)
{
    char *s = "hello";

    printf("real strlen: %zu\n", strlen(s));
    printf("ft_strlen:   %zu\n", ft_strlen(s));

    return 0;
}