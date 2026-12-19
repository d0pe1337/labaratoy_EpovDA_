#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <conio.h>   // _getch() (Windows: Visual Studio / Code::Blocks / Dev-C++)

#define KEY_UP    72
#define KEY_DOWN  80
#define KEY_ENTER 13
#define KEY_ESC   27

#define MENU_SIZE      5
#define MAX_TRAP 10000000
#define ROOT (-3.0543959239555494)   // корень уравнения x^3 + 2x^2 + 3x + 19 = 0

const char* menuItems[MENU_SIZE] = {
    "Enter limits",
    "Number of trapezoids",
    "Calculate integral",
    "Calculate errors",
    "Exit" 
};

int    selected = 0;   // выбранный пункт меню (0..4)
int    n = 0;          // количество трапеций
double a = 0, b = 0;   // пределы интегрирования
double integral1 = 0;  // точное значение (формула Ньютона-Лейбница)
double integral2 = 0;  // значение методом трапеций
double error1 = 0;     // абсолютная погрешность
double error2 = 0;     // относительная погрешность, %

int limitsSet = 0;     // 1, если пределы введены
int integralDone = 0;  // 1, если интеграл вычислен

void waitKey()
{
    printf("\nPress any key to continue...\n");
    _getch();
}

// Очищает остаток текущей строки ввода, безопасно при EOF
void FlushLine()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

// Отрисовка меню
void Menu(int current)
{
    system("cls");
    printf("Menu\n");
    printf("Use UP/DOWN keys and ENTER to select, ESC to exit.\n");
    printf("Function: F = 1*x^3 + 2*x^2 + 3*x + 19 || root = %.4f\n\n", ROOT);

    for (int i = 0; i < MENU_SIZE; i++)
        printf(i == current ? "> %s\n" : "  %s\n", menuItems[i]);
}

// Ввод пределов (передаются по ссылке)
void InputLimit(double* left, double* right)
{
    system("cls");
    printf("You selected: %s\n", menuItems[selected]);
    printf("Integration limits: x >= %.4f, enter two numbers separated by space\n", ROOT);

    int f = 0;
    do {
        printf("Enter limits:\n");
        int rmp = scanf("%lf %lf", left, right);
        FlushLine();   // отбрасываем мусор после числа

        if (rmp < 2) {
            printf("Error: please enter numbers.\n");
            continue;
        }
        if (*left < ROOT || *right < ROOT) {
            printf("Error: limits must be not less than %.4f. Try again.\n", ROOT);
            continue;
        }
        if (*left >= *right) {
            printf("Error: left limit must be less than right limit. Try again.\n");
            continue;
        }
        f = 1;
    } while (!f);

    limitsSet = 1;
    integralDone = 0;   // старые результаты больше недействительны
    printf("Limits saved successfully!\n");
    waitKey();
}

// Ввод количества трапеций (передаётся по ссылке)
void Trapezoid(int* count)
{
    system("cls");
    printf("You selected: %s\n", menuItems[selected]);
    printf("Enter number of trapezoids:\n");

    int f = 0;
    do {
        int rmp = scanf("%d", count);
        FlushLine();   // отбрасываем случайный «мусор» после числа

        if (rmp < 1) {
            printf("Error: please enter an integer.\n");
            continue;
        }
        if (*count <= 0) {
            printf("Value must be greater than 0\n");
            continue;
        }
        if (*count > MAX_TRAP) {
            printf("Value is too large (max %d). Try again.\n", MAX_TRAP);
            continue;
        }
        f = 1;
    } while (!f);
    integralDone = 0;   // старые результаты больше недействительны
    printf("Number of trapezoids saved!\n");
    waitKey();
}

// Заданная функция
double FunctionY(double x)
{
    return x * x * x + 2 * x * x + 3 * x + 19;
}

// Первообразная: x^4/4 + 2x^3/3 + 3x^2/2 + 19x
double Antiderivative(double x)
{
    return x * x * x * x / 4.0 + 2.0 * x * x * x / 3.0 + 3.0 * x * x / 2.0 + 19.0 * x;
}

// Точный интеграл по формуле Ньютона-Лейбница (параметры передаются по значению)
double ExactMethod(double x1, double x2)
{
    return Antiderivative(x2) - Antiderivative(x1);
}

// Метод трапеций (параметры передаются по значению)
double NumericalMethod(int cnt, double left, double right)
{
    double h = (right - left) / cnt;
    double sum = (FunctionY(left) + FunctionY(right)) / 2.0;

    for (int i = 1; i < cnt; i++)
        sum += FunctionY(left + i * h);
    
    double res = h * sum;
    return res;
}

// Вычислить интеграл обоими способами и показать результаты
void CalculateIntegral(int cnt, double left, double right)
{
    system("cls");
    printf("You selected: %s\n\n", menuItems[selected]);

    if (!limitsSet)
        printf("Please enter limits first (item 1).\n");
    else if (cnt <= 0)
        printf("Please enter number of trapezoids first (item 2).\n");
    else
    {
        integral1 = ExactMethod(left, right);
        integral2 = NumericalMethod(cnt, left, right);
        integralDone = 1;

        printf("Limits: [%g; %g], trapezoids: %d\n\n", left, right, cnt);
        printf("Exact integral:       %.15f\n", integral1);
        printf("Trapezoidal method:   %.15f\n", integral2);
    }
    waitKey();
}

// Абсолютная погрешность
double CalculateError()
{
    return fabs(integral1 - integral2);
}

// Относительная погрешность, %
double CalculateErrorOtns()
{
    if (integral1 == 0)
        return 0;
    return fabs(integral1 - integral2) / fabs(integral1) * 100.0;
}

// Вычислить обе погрешности и показать результаты
void ShowErrors()
{
    system("cls");
    printf("You selected: %s\n\n", menuItems[selected]);

    if (!integralDone)
        printf("Please calculate the integral first (item 3).\n");
    else
    {
        error1 = CalculateError();
        error2 = CalculateErrorOtns();
        printf("Absolute error: %.15f\n", error1);
        printf("Relative error: %.6f%%\n", error2);
    }
    waitKey();
}

int main()
{
    int running = 1;
    int ch;

    while (running)
    {
        Menu(selected);
        ch = _getch();
        if (ch == 0 || ch == 224)   // стрелки приходят двумя байтами
            ch = _getch();

        if (ch == KEY_UP)                    // код KEY_UP = 72
            selected = (selected > 0) ? selected - 1 : MENU_SIZE - 1;
        else if (ch == KEY_DOWN)             // код KEY_DOWN = 80
            selected = (selected < MENU_SIZE - 1) ? selected + 1 : 0;
        else if (ch == KEY_ENTER)            // код KEY_ENTER = 13
        {
            switch (selected)
            {
            case 0:
                InputLimit(&a, &b);          // по ссылке (указатели)
                break;
            case 1:
                Trapezoid(&n);               // по ссылке (указатель)
                break;
            case 2:
                CalculateIntegral(n, a, b);  // по значению
                break;
            case 3:
                ShowErrors();
                break;
            case 4:
                running = 0;
                break;
            default:    // сюда попасть нельзя, это страховка
                break;
            }
        }
        else if (ch == KEY_ESC)    // код KEY_ESC = 27
            running = 0;
    }

    printf("Program finished.\n");
    return 0;
}