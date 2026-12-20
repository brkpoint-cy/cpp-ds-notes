#include <cstdio>

int main()
{
    int n, k;
    scanf("%d %d", &n, &k);

    char res[40];
    int idx = 0;

    if (n == 0)
    {
        res[idx++] = '0';
    }

    while (n > 0 && idx < static_cast<int>(sizeof(res)))
    {
        int digit = n % k;
        res[idx++] = (digit < 10) ? (char)(digit + '0') : (char)(digit - 10 + 'A');
        n = n / k;
    }

    for (int i = idx - 1; i >= 0; i--)
    {
        printf("%c", res[i]);
    }

    putchar('\n');
    return 0;
}
