#include <stdio.h>
#include <stdlib.h>
#include <windows.h>
#include <conio.h>

// Исходная функция:
double f(double x)
{
    return 2.0 * x * x * x + 3.0 * x + 2.0;
}

// Первообразная для f(x)
double F(double x)
{
    return 0.5 * x * x * x * x + 1.5 * x * x + 2.0 * x;
}

// Поиск корня f(x) = 0 на отрезке [-1; 0] делением пополам
double findRoot(void)
{
    double l = -1.0, r = 0.0, m;
    while (r - l > 1e-9)
    {
        m = (l + r) / 2.0;
        if (f(m) < 0.0)
            l = m;
        else
            r = m;
    }
    return (l + r) / 2.0;
}

// Меню с выбором клавишами стрелками на клавиатуре
int menu(void)
{
    const char *items[7] = {
        "1. Ввод пределов интегрирования",
        "2. Ввод шага интегрирования",
        "3. Вывод информации о функции и корне",
        "4. Численный расчет (метод трапеций)",
        "5. Расчет точного значения",
        "6. Оценка абсолютной и относительной погрешности",
        "7. Выход из программы"};

    int sel = 0, chosen = 0;
    while (!chosen)
    {
        system("cls");
        printf("Выберите пункт меню (стрелки ВВЕРХ/ВНИЗ и Enter):\n\n");

        for (int i = 0; i < 7; i++)
        {
            if (i == sel)
                printf(" >> [ %s ] <<\n", items[i]);
            else
                printf("      %s\n", items[i]);
        }

        int key = _getch();
        if (key == 0 || key == 224)
        {
            key = _getch();
            if (key == 72 && sel > 0)
                sel--;
            if (key == 80 && sel < 6)
                sel++;
        }
        else if (key == 13)
        {
            chosen = 1;
        }
    }
    system("cls");
    return sel + 1;
}

// Ввод числа с проверкой на корректность ввода
double inputDouble(const char *msg)
{
    double x = 0.0;
    char c;
    int ok = 0;

    while (!ok)
    {
        printf("%s", msg);
        if (scanf("%lf%c", &x, &c) == 2 && c == '\n')
        {
            ok = 1;
        }
        else
        {
            printf("Ошибка! Введите число (дробь через точку, например -2.5).\n");
            while (getchar() != '\n')
                ;
        }
    }
    return x;
}

// Ввод пределов интегрирования
void inputLimits(double *a, double *b, double root)
{
    int ok = 0;
    printf("=== Ввод пределов интегрирования ===\n\n");
    while (!ok)
    {
        *a = inputDouble("Нижний предел a = ");
        *b = inputDouble("Верхний предел b = ");
        if (*a >= *b)
        {
            printf("Ошибка! Нужно, чтобы a < b.\n\n");
        }
        else if (*b <= root)
        {
            printf("Ошибка! Весь отрезок лежит в отрицательной части по оси OY\n");
            printf("Введите верхний предел больше корня: %.6lf\n\n", root);
        }
        else
        {
            ok = 1;
        }
    }
    if (*a < root)
    {
        printf("Нижний предел a = %.4lf меньше корня x0 = %.6lf\n", *a, root);
        printf("Нижний предел автоматически обрезан по корню: a = %.6lf\n", root);
        *a = root;
    }
    printf("\nСохранено: [%.6lf; %.6lf]\n", *a, *b);
}

// Ввод шага интегрирования
double inputStep(void)
{
    double h = 0.0;
    int ok = 0;
    printf("=== Ввод шага интегрирования ===\n\n");
    while (!ok)
    {
        h = inputDouble("Шаг интегрирования h = ");
        if (h > 0.0)
            ok = 1;
        else
            printf("Ошибка! Шаг должен быть > 0.\n\n");
    }
    printf("\nСохранено: h = %.6lf\n", h);
    return h;
}

// Вывод информации о функции и корне
void printInfo(double root)
{
    printf("=== Информация о функции ===\n\n");
    printf("Функция: f(x) = 2*x^3 + 0*x^2 + 3*x + 2\n");
    printf("Корень уравнения f(x) = 0: x0 = %.6lf\n", root);
    printf("Область, где f(x) >= 0 (выше оси OX): x >= %.6lf\n", root);
}

// Численный расчет методом трапеций
double trapezoid(double a, double b, double h, double root)
{
    double sum = 0.0;
    if (b > root)
    {
        if (a < root)
            a = root;

        double x = a;
        double y1 = f(x);
        while (x < b)
        {
            double next = x + h;
            if (next > b)
                next = b;

            double y2 = f(next);
            sum += (y1 + y2) / 2.0 * (next - x);
            y1 = y2;
            x = next;
        }
    }
    return sum;
}

// Точный расчет по формуле Ньютона-Лейбница
double exactIntegral(double a, double b, double root)
{
    double res = 0.0;
    if (b > root)
    {
        if (a < root)
            a = root;
        double fb = F(b);
        double fa = F(a);
        res = fb - fa;
    }
    return res;
}

// Оценка абсолютной и относительной погрешности
void printErrors(double numArea, double exactArea)
{
    double absErr = exactArea - numArea;
    if (absErr < 0.0)
        absErr = -absErr;

    printf("=== Оценка погрешности ===\n\n");
    printf("Численное значение: %.6lf кв. ед.\n", numArea);
    printf("Точное значение:    %.6lf кв. ед.\n", exactArea);
    printf("Абсолютная погрешность: %.6lf кв. ед.\n", absErr);

    if (exactArea == 0.0)
    {
        printf("Относительная погрешность: не определена (точное значение равно 0)\n");
    }
    else
    {
        double relErr = (absErr / exactArea) * 100.0;
        printf("Относительная погрешность: %.8lf %%\n", relErr);
    }
}
// Главный метод программы
int main()
{
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);

    double root = findRoot();
    double a = 0.0, b = 0.0, h = 0.0;
    double numArea = 0.0, exactArea = 0.0;
    int hasLimits = 0, hasStep = 0, hasNum = 0, hasExact = 0;
    int variant = 0;

    while (variant != 7)
    {
        variant = menu();

        switch (variant)
        {
        case 1:
            inputLimits(&a, &b, root);
            hasLimits = 1;
            hasNum = 0;
            hasExact = 0;
            break;
        case 2:
            h = inputStep();
            hasStep = 1;
            hasNum = 0;
            break;
        case 3:
            printInfo(root);
            break;
        case 4:
            if (!hasLimits || !hasStep)
            {
                printf("Ошибка! Сначала введите пределы (пункт 1) и шаг (пункт 2).\n");
            }
            else
            {
                numArea = trapezoid(a, b, h, root);
                hasNum = 1;
                printf("=== Численный расчет (метод трапеций) ===\n\n");
                printf("Отрезок: [%.6lf; %.6lf], шаг: %.6lf\n", a, b, h);
                printf("Площадь фигуры (y >= 0): %.6lf кв. ед.\n", numArea);
            }
            break;
        case 5:
            if (!hasLimits)
            {
                printf("Ошибка! Сначала введите пределы интегрирования (пункт 1).\n");
            }
            else
            {
                exactArea = exactIntegral(a, b, root);
                hasExact = 1;
                printf("=== Точное значение интеграла ===\n\n");
                printf("Отрезок: [%.6lf; %.6lf]\n", a, b);
                printf("Точная площадь фигуры (y >= 0): %.6lf кв. ед.\n", exactArea);
            }
            break;
        case 6:
            if (!hasNum || !hasExact)
            {
                printf("Ошибка! Сначала выполните численный (пункт 4) и точный (пункт 5) расчеты.\n");
            }
            else
            {
                printErrors(numArea, exactArea);
            }
            break;
        case 7:
            printf("Выход из программы.\n");
            break;
        }

        if (variant != 7)
        {
            printf("\n");
            system("pause");
        }
    }

    return 0;
}