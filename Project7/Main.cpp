#include <cmath>
#include <functional>
#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

using Func = std::function<double(double)>;

// 1. Метод средних прямоугольников
double midpoint(const Func& f, double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0.0;

    for (int i = 0; i < n; ++i)
    {
        sum += f(a + (i + 0.5) * h);
    }

    return sum * h;
}

// 2. Метод трапеций
double trapezoid(const Func& f, double a, double b, int n)
{
    double h = (b - a) / n;
    double sum = 0.5 * (f(a) + f(b));

    for (int i = 1; i < n; ++i)
    {
        sum += f(a + i * h);
    }

    return sum * h;
}

// 3. Метод Симпсона 
double simpson(const Func& f, double a, double b, int n)
{
    if (n % 2 != 0)
    {
        n++;
    }

    double h = (b - a) / n;
    double sum = f(a) + f(b);

    for (int i = 1; i < n; ++i)
    {
        if (i % 2 != 0)
        {
            sum += 4.0 * f(a + i * h);
        }
        else
        {
            sum += 2.0 * f(a + i * h);
        }
    }

    return sum * h / 3.0;
}

// Погрешность и отношение погрешностей
void printCell(double error, double ratio)
{
    std::cout << " | ";
    std::cout << std::scientific << std::setprecision(3) << std::setw(12) << error;
    std::cout << std::fixed << std::setprecision(2) << std::setw(8) << ratio;
}

int main()
{
    auto f = [](double x)
        {
            return std::exp(x);
        };

    double a = 0.0;
    double b = 1.0;
    double exact = std::exp(1.0) - 1.0;

    std::vector<int> ns = { 4, 8, 16, 32, 64 };

    std::vector<int> allNs = ns;
    allNs.push_back(ns.back() * 2);

    std::vector<double> errRect;
    std::vector<double> errTrap;
    std::vector<double> errSimp;

    for (int n : allNs)
    {
        errRect.push_back(std::fabs(exact - midpoint(f, a, b, n)));
        errTrap.push_back(std::fabs(exact - trapezoid(f, a, b, n)));
        errSimp.push_back(std::fabs(exact - simpson(f, a, b, n)));
    }

    std::cout << "f(x) = e^x на [0, 1]" << "\n";
    std::cout << "I_точн = " << std::fixed << std::setprecision(15) << exact << "\n";
    std::cout << "\n";

    // Заголовок таблицы
    std::cout << std::left << std::setw(4) << "n";
    std::cout << " | " << std::right << std::setw(20) << "Прямоугольники";
    std::cout << " | " << std::setw(20) << "Трапеции";
    std::cout << " | " << std::setw(20) << "Симпсон";
    std::cout << "\n";

    std::cout << std::left << std::setw(4) << "";
    for (int k = 0; k < 3; ++k)
    {
        std::cout << " | " << std::right << std::setw(12) << "E" << std::setw(8) << "Ratio";
    }
    std::cout << "\n";

    std::cout << std::string(4 + 3 * 23, '-') << "\n";

    // Строки таблицы
    for (size_t i = 0; i < ns.size(); ++i)
    {
        std::cout << std::left << std::setw(4) << ns[i];

        std::cout << std::right;
        printCell(errRect[i], errRect[i] / errRect[i + 1]);
        printCell(errTrap[i], errTrap[i] / errTrap[i + 1]);
        printCell(errSimp[i], errSimp[i] / errSimp[i + 1]);

        std::cout << "\n";
    }

    return 0;
}