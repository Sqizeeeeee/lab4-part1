#include "solution.h"
#include <iostream>

int main() {
    std::vector<MethodResult> all_results;
    std::vector<double> epsilons = {1e-6, 1e-11};
    
    double a = 1.0, b = 2.0;
    double x0_simple = 1.5;
    double x0_newton = 2.0;
    
    std::cout << "Solving equation: e^x - x^2 - 2 = 0" << std::endl;
    std::cout << "Interval: [" << a << ", " << b << "]" << std::endl << std::endl;
    
    for (double epsilon : epsilons) {
        std::cout << "=== Precision: " << epsilon << " ===" << std::endl;
        
        auto bisection_result = NonlinearSolver::bisection(a, b, epsilon);
        all_results.push_back(bisection_result);
        std::cout << "Bisection: root = " << bisection_result.root 
                  << ", iterations = " << bisection_result.iterations << std::endl;
        
        auto simple_result = NonlinearSolver::simple_iteration(x0_simple, epsilon);
        all_results.push_back(simple_result);
        std::cout << "Simple iteration: root = " << simple_result.root 
                  << ", iterations = " << simple_result.iterations << std::endl;
        
        auto newton_result = NonlinearSolver::newton(x0_newton, epsilon);
        all_results.push_back(newton_result);
        std::cout << "Newton: root = " << newton_result.root 
                  << ", iterations = " << newton_result.iterations << std::endl;
        
        std::cout << std::endl;
    }
    
    NonlinearSolver::saveIterationsToCSV(all_results, "iterations.csv");
    NonlinearSolver::saveSummaryToCSV(all_results, "summary.csv");
    
    std::cout << "Results saved to iterations.csv and summary.csv" << std::endl;
    
    return 0;
}