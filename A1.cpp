#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <iomanip>
#include <algorithm>

struct Circle {
    double x, y, r;
    double r_sq; // Квадрат радиуса
};

// Проверяет, что точка (x, y) внутри всех кругов
bool isInside(double x, double y, const std::vector<Circle>& circles) {
    for (const auto& c : circles) {
        if (((x - c.x) * (x - c.x) + (y - c.y) * (y - c.y)) > c.r_sq) {
            return false;
        }
    }
    return true;
}

// Запускает одну симуляцию Монте-Карло
double calculate_s_approx(long long N, 
                          const std::vector<Circle>& circles,
                          double min_x, double max_x, 
                          double min_y, double max_y,
                          std::mt19937& gen)
{
    double s_rec = (max_x - min_x) * (max_y - min_y);
    
    std::uniform_real_distribution<> dis_x(min_x, max_x);
    std::uniform_real_distribution<> dis_y(min_y, max_y);
    
    long long M = 0; // Счетчик попаданий
    for (long long i = 0; i < N; ++i) {
        double x = dis_x(gen);
        double y = dis_y(gen);
        if (isInside(x, y, circles)) {
            M++;
        }
    }
    
    return (static_cast<double>(M) / N) * s_rec;
}


int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);
    
    // Круги из постановки задачи A1
    std::vector<Circle> circles = {
        {1.0, 1.0, 1.0, 1.0},
        {1.5, 2.0, std::sqrt(5.0) / 2.0, 1.25}, 
        {2.0, 1.5, std::sqrt(5.0) / 2.0, 1.25}
    };

    // Точное значение S
    double pi = acos(-1.0);
    double S_exact = 0.25 * pi + 1.25 * asin(0.8) - 1.0; 

    std::random_device rd;
    std::mt19937 gen(rd());

    // Вывод в "CSV" формате
    std::cout << std::fixed << std::setprecision(15);
    std::cout << "region,N,S_approx,S_exact,rel_error\n";
    
    // Симуляция для "широкой" области
    double wide_min_x = 0.0, wide_max_x = 3.0;
    double wide_min_y = 0.0, wide_max_y = 3.0;
    
    for (long long N = 100; N <= 100000; N += 500) {
        double s_approx = calculate_s_approx(N, circles, 
                                           wide_min_x, wide_max_x, 
                                           wide_min_y, wide_max_y, 
                                           gen);
        double rel_error = std::abs(s_approx - S_exact) / S_exact;
        std::cout << "wide," << N << "," << s_approx << "," << S_exact << "," << rel_error << "\n";
    }

    // Симуляция для "узкой" области
    double narrow_min_x = 0.75, narrow_max_x = 2.25;
    double narrow_min_y = 0.75, narrow_max_y = 2.25;

    for (long long N = 100; N <= 100000; N += 500) {
        double s_approx = calculate_s_approx(N, circles, 
                                           narrow_min_x, narrow_max_x, 
                                           narrow_min_y, narrow_max_y, 
                                           gen);
        double rel_error = std::abs(s_approx - S_exact) / S_exact;
        std::cout << "narrow," << N << "," << s_approx << "," << S_exact << "," << rel_error << "\n";
    }

    return 0;
}