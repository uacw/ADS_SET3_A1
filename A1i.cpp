#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <iomanip>
#include <algorithm>

// Структура для круга
struct Circle {
    double x, y, r;
    double r_sq; // Квадрат радиуса, для быстрой проверки
};

// Проверяет, что точка (x, y) внутри всех кругов
bool isInside(double x, double y, const std::vector<Circle>& circles) {
    for (const auto& c : circles) {
        // Сравниваем квадраты расстояний, чтобы избежать sqrt()
        if (((x - c.x) * (x - c.x) + (y - c.y) * (y - c.y)) > c.r_sq) {
            return false;
        }
    }
    return true;
}

int main() {
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    std::vector<Circle> circles(3);
    for (int i = 0; i < 3; ++i) {
        std::cin >> circles[i].x >> circles[i].y >> circles[i].r;
        circles[i].r_sq = circles[i].r * circles[i].r;
    }

    // Находим "широкий" прямоугольник, охватывающий все круги
    double min_x = circles[0].x - circles[0].r;
    double max_x = circles[0].x + circles[0].r;
    double min_y = circles[0].y - circles[0].r;
    double max_y = circles[0].y + circles[0].r;

    for (int i = 1; i < 3; ++i) {
        min_x = std::min(min_x, circles[i].x - circles[i].r);
        max_x = std::max(max_x, circles[i].x + circles[i].r);
        min_y = std::min(min_y, circles[i].y - circles[i].r);
        max_y = std::max(max_y, circles[i].y + circles[i].r);
    }

    double s_rec = (max_x - min_x) * (max_y - min_y);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis_x(min_x, max_x);
    std::uniform_real_distribution<> dis_y(min_y, max_y);

    // N - общее число точек
    long long n = 5000000;
    // M - счетчик попаданий
    long long m = 0;

    // Главный цикл Монте-Карло
    for (long long i = 0; i < n; ++i) {
        double x = dis_x(gen);
        double y = dis_y(gen);
        if (isInside(x, y, circles)) {
            m++;
        }
    }

    // S_approx = (M / N) * S_rec
    double s_approx = (static_cast<double>(m) / n) * s_rec;

    std::cout << std::fixed << std::setprecision(20) << s_approx << "\n";

    return 0;
}