#include <stdio.h>
#include <string.h>
#include <math.h>

int calcular(double a, double b, char op, double *pr)
{
    switch (op)
    {

    case '+':
        *pr = a + b;
        break;
    case '-':
        *pr = a - b;
        break;
    case '*':
        *pr = a * b;
        break;
    case '/':
        *pr = a / b;
        break;
    case 'p':
        *pr = pow(a, b);
        break;
    case 'r':
        *pr = sqrt(a);
        break;
    case 'f':
    {
        double fat = 1.0;
        int n = (int)a;
        for (int i = 1; i <= n; i++)
        {
            fat *= i;
        }
        *pr = fat;
        break;
    }
    default:
        return 0;
    }
    return 1;
}

int main()
{
    printf("Calculadora em C!\n");
    printf("\nOperadores: \n '+' = adicao\n '-' = subtracao\n '*' = multiplicacao\n '/' = divisao\n 'p' = potencia\n 'r' = raiz\n 'f' = fatorial\n");
    double a, b = 0;
    char op;
    double resultado;
    printf("\nDigite o numero: ");
    scanf("%lf", &a);
    printf("\nDigite o operador: ");
    scanf(" %c", &op);
    if (strchr("+-*/prf", op) == NULL)
    {
        printf("\nOperacao invalida!\n");
        return 0;
    }

    if (op != 'r' && op != 'f')
    {
        printf("\nDigite outro numero: \n");
        scanf("%lf", &b);
    }

    if (op == '/' && b == 0)
    {
        printf("\nImpossivel divisao por zero!\n");
    }
    else if (op == 'r' && a < 0)
    {
        printf("\nNao existe raiz quadrada de numero negativo!\n");
    }
    else if (op == 'f' && a < 0)
    {
        printf("\nNao existe fatorial de numero negativo!\n");
    }
    else
    {
        calcular(a, b, op, &resultado);
        printf("\nResultado: %.2lf\n", resultado);
        printf("\nVolte sempre!\n");
    }
    return 0;
}