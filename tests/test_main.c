#include <stdio.h>
#include <stdlib.h>

void test_strlen(void);
void test_strcpy(void);

int main(void)
{
    printf("Running ft_strlen tests...\n");

    test_strlen();

    printf("All ft_strlen tests passed.\n");

    printf("Running ft_strcpy tests...\n");
    test_strcpy();
    printf("All ft_strcpy tests passed.\n");

    return EXIT_SUCCESS;
}