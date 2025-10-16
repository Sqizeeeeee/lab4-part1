#ifndef SOLUTION_H
#define SOLUTION_H


#include <vector>
#include <string>

struct IterationData {
    int iteration;
    double a, b ,c;
    double f_c;
    double interval_length;
    double delta_x;
};

struct MethodResult {
    std::string method;
    double epsilon;
    double root;
    int iterations;
    double function_value;
    std::vector<IterationData> iteration_data;
};

class NonlinearSolver {
    private:
    static double f(double x);
    static double df(double x);
    static double phi(double x);

public:
    static MethodResult bisection(double a, double b, double epsilon, int max_iterations = 1000);
    static MethodResult simple_iteration(double x0, double epsilon, int max_iterations = 1000);
    static MethodResult newton(double x0, double epsilon, int max_iterations = 1000);

    static void saveIterationsToCSV(const std::vector<MethodResult>& results, const std::string& filename);
    static void saveSummaryToCSV(const std::vector<MethodResult>& results, const std::string& filename);
};

#endif