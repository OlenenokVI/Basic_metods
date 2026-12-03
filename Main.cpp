#include <iostream>
#include <cmath>
#include <functional>
#include <iomanip>
#include <vector>
#include <string>
#include <windows.h>

// 1. Метод средних прямоугольников
double middleRectangles(std::function<double(double)> f, double a, double b, int n) {
    double h = (b - a) / n; 
    double sum = 0.0;

    for (int i = 0; i < n; ++i) {
        double x_mid = a + i * h + h / 2.0;
        sum += f(x_mid);
    }

    return sum * h;
}

// 2. Метод трапеций
double trapezoids(std::function<double(double)> f, double a, double b, int n) {
    double h = (b - a) / n;
    double sum = (f(a) + f(b)) / 2.0;

    for (int i = 1; i < n; ++i) {
        double x_i = a + i * h;
        sum += f(x_i); 
    }

    return sum * h;
}

// 3. Метод Симпсона (парабол)
double simpsons(std::function<double(double)> f, double a, double b, int n) {
    if (n % 2 != 0) {
        std::cout << "для метода Симпсона n было увеличено до четного\n";
        n++;
    }

    double h = (b - a) / n;
    double sum = f(a) + f(b);

    for (int i = 1; i < n; ++i) {
        double x_i = a + i * h;
        if (i % 2 == 0) {
            sum += 2.0 * f(x_i); // Четные индексы
        }
        else {
            sum += 4.0 * f(x_i); // Нечетные индексы
        }
    }

    return (h / 3.0) * sum;
}

int main() {
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);

    auto f = [](double x) { return std::exp(x); }; // функция для примера (из практич части)

    double a = 0.0;
    double b = 1.0;
    int n = 4; // количество разбиений отрезка n

    double exact_value = std::exp(1.0) - 1.0;

    // для Задания 1 (один расчет для n = 4)
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "Точное значение: " << exact_value << "\n\n";

    double res_rect = middleRectangles(f, a, b, n);
    double res_trap = trapezoids(f, a, b, n);
    double res_simp = simpsons(f, a, b, n);

    std::cout << "<< Задание 1 >>\n";
    std::cout << "Метод средних прямоугольников:\n";
    std::cout << "  Значение: " << res_rect << "\n";
    std::cout << "  Погрешность: " << std::abs(exact_value - res_rect) << "\n\n";

    std::cout << "Метод трапеций:\n";
    std::cout << "  Значение: " << res_trap << "\n";
    std::cout << "  Погрешность: " << std::abs(exact_value - res_trap) << "\n\n";

    std::cout << "Метод Симпсона:\n";
    std::cout << "  Значение: " << res_simp << "\n";
    std::cout << "  Погрешность: " << std::abs(exact_value - res_simp) << "\n\n";

    // для Задания 2 
    std::vector<int> n_values = { 4, 8, 16, 32, 64 };
    std::vector<double> err_rect, err_trap, err_simp;

    for (int n : n_values) {
        err_rect.push_back(std::abs(exact_value - middleRectangles(f, a, b, n)));
        err_trap.push_back(std::abs(exact_value - trapezoids(f, a, b, n)));
        err_simp.push_back(std::abs(exact_value - simpsons(f, a, b, n)));
    }

    std::cout << "<< Задание 2 >>\n";
    std::cout << std::string(96, '-') << "\n";
    std::cout << std::left;
    std::cout << std::setw(6) << "n"
        << "| " << std::setw(14) << "Метод Ср прямоугол" << "| " << std::setw(10) << "Ratio"
        << "| " << std::setw(14) << "Метод Трапеций" << "| " << std::setw(10) << "Ratio"
        << "| " << std::setw(14) << "Метод Симпсона" << "| " << std::setw(10) << "Ratio" << "\n";
    std::cout << std::string(96, '-') << "\n";

    std::cout << std::fixed << std::setprecision(8);

    for (size_t i = 0; i < n_values.size(); ++i) {
        std::cout << std::setw(6) << n_values[i] << "| ";

        // Прямоугольники
        std::cout << std::setw(18) << err_rect[i] << "| ";
        if (i < n_values.size() - 1) std::cout << std::setw(10) << (err_rect[i] / err_rect[i + 1]) << "| ";
        else std::cout << std::setw(10) << "-" << "| ";

        // Трапеции
        std::cout << std::setw(14) << err_trap[i] << "| ";
        if (i < n_values.size() - 1) std::cout << std::setw(8) << (err_trap[i] / err_trap[i + 1]) << "| ";
        else std::cout << std::setw(10) << "-" << "| ";

        // Симпсон
        std::cout << std::setw(14) << err_simp[i] << "| ";
        if (i < n_values.size() - 1) {
            double ratio = (err_simp[i + 1] == 0.0) ? 0.0 : (err_simp[i] / err_simp[i + 1]);
            std::cout << std::setw(10) << ratio << "| ";
        }
        else {
            std::cout << std::setw(11) << "-" << "| ";
        }
        std::cout << "\n";
    }



    return 0;
}




