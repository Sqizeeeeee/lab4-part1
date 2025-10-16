#include "solution.h"
#include <fstream>
#include <cmath>
#include <iostream>
#include <iomanip>


// Вариант 18 исходная функция: f(x) = e^x - x^2 - 2
double NonlinearSolver::f(double x) {
    return std::exp(x) - x*x - 2;
}

// Производная для метода Ньютона: f'(x) = e^x - 2x
double NonlinearSolver::df(double x) {
    return std::exp(x) - 2*x;
}

// Функция для метода простых итераций: phi(x) = ln(x^2 + 2)
double NonlinearSolver::phi(double x) {
    return std::log(x*x + 2);
}

// Половинное деление
MethodResult NonlinearSolver::bisection(double a, double b, double epsilon, int max_iterations) {
    MethodResult result;
    result.method = "bisection";
    result.epsilon = epsilon;

    double fa = f(a);
    double fb = f(b);

    for (int n = 0; n < max_iterations; n++) {
        double c = (a + b) / 2.0;
        double fc = f(c);
        double interval_length = b - a;


        IterationData data;
        data.iteration = n;
        data.a = a;
        data.b = b;
        data.c = c;
        data.f_c = fc;
        data.interval_length = interval_length;
        data.delta_x = 0;

        result.iteration_data.push_back(data);

        if (interval_length < 2 * epsilon || std::abs(fc) < epsilon) {
            result.root = c;
            result.iterations = n + 1;
            result.function_value = fc;
            break;
        }

        if (fa * fc < 0) {
            b = c;
            fb = fc;
        }
        else {
            a = c;
            fa = fc;
        }
    }
    return result;
}

MethodResult NonlinearSolver::simple_iteration(double x0, double epsilon, int max_iterations) {
    MethodResult result;
    result.method = "simple_iteration";
    result.epsilon = epsilon;

    double x_prev = x0;

    for (int n = 0; n < max_iterations; n++) {
        double x_next = phi(x_prev);
        double delta_x = std::abs(x_next - x_prev);
        double fx = f(x_next);

        IterationData data;
        data.iteration = n;
        data.a = x_prev;
        data.b = x_next;
        data.c = x_next;
        data.f_c = fx;
        data.interval_length = 0;
        data.delta_x = delta_x;

        result.iteration_data.push_back(data);

        if (delta_x < epsilon || std::abs(fx) < epsilon) {
            result.root = x_next;
            result.iterations = n + 1;
            result.function_value = fx;
            break;
        }

        x_prev = x_next;
    }
    return result;
}

MethodResult NonlinearSolver::newton(double x0, double epsilon, int max_iterations) {
    MethodResult result;
    result.method = "newton";
    result.epsilon = epsilon;

    double x_prev = x0;

    for (int n = 0; n < max_iterations; n++) {
        double fx = f(x_prev);
        double dfx = df(x_prev);

        if (std::abs(dfx) < 1e-15) {
            std::cerr << "Warninf: derivative is too small at iteration " << n << "\n";
            break;
        }

        double x_next = x_prev - fx / dfx;
        double delta_x = std::abs(x_next - x_prev);
        double fx_next = f(x_next);

        IterationData data;
        data.iteration = n;
        data.a = x_prev;
        data.b = x_next;
        data.c = x_next;
        data.f_c = fx_next;
        data.interval_length = 0;
        data.delta_x = delta_x;

        result.iteration_data.push_back(data);


        if (delta_x < epsilon || std::abs(fx_next) < epsilon) {
            result.root = x_next;
            result.iterations = n + 1;
            result.function_value = fx_next;
            break;
        }

        x_prev = x_next;
    }

    return result;
}


// Сохранение детальных итераций в CSV
void NonlinearSolver::saveIterationsToCSV(const std::vector<MethodResult>& results, const std::string& filename) {
    std::ofstream file(filename);
    file << "method,epsilon,iteration,a,b,c,f_c,interval_length,delta_x" << '\n';

    for (const auto& result : results) {
        for (const auto& data : result.iteration_data) {
            file << result.method << "," 
            << std::scientific << std::setprecision(1) << result.epsilon << "," 
            << data.iteration << "," << std::fixed << std::setprecision(10) 
            << data.a << "," << data.b << "," << data.c << "," 
            << std::scientific << std::setprecision(10) << data.f_c << "," 
            << data.interval_length << "," 
            << data.delta_x << "\n";
        }
    }
    file.close();
}

// Сохранение итоговой таблицы в CSV
void NonlinearSolver::saveSummaryToCSV(const std::vector<MethodResult>& results, const std::string& filename) {
    std::ofstream file(filename);
    file << "method,epsilon,root,iterations,function_value" << std::endl;
    
    for (const auto& result : results) {
        file << result.method << ","
             << std::scientific << std::setprecision(1) << result.epsilon << ","
             << std::fixed << std::setprecision(10) << result.root << ","
             << result.iterations << ","
             << std::scientific << std::setprecision(10) << result.function_value << std::endl;
    }
    file.close();
}