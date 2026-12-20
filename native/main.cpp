#include <cstdlib>
#include <iostream>
#include <string>

int factorial(int n) {
    if (n < 0) return -1;
    int result = 1;
    for (int i = 2; i <= n; ++i) result *= i;
    return result;
}

int fib(int n) {
    int a = 0, b = 1;
    for (int i = 0; i < n; ++i) {
        int next = a + b;
        a = b;
        b = next;
    }
    return a;
}

bool self_test() {
    if (factorial(0) != 1 || factorial(5) != 120 || factorial(-1) != -1) return false;
    if (fib(0) != 0 || fib(1) != 1 || fib(10) != 55) return false;
    return true;
}

int main(int argc, char** argv) {
    if (argc > 1 && std::string(argv[1]) == "--self-test") {
        if (!self_test()) {
            std::cerr << "cpp self-test failed\n";
            return 1;
        }
        std::cout << "cpp self-test passed\n";
        return 0;
    }
    const char* greeting = std::getenv("GREETING");
    const char* app_env = std::getenv("APP_ENV");
    std::cout << (greeting ? greeting : "hello-from-cpp")
              << " (cpp, env=" << (app_env ? app_env : "local") << ")\n";
    std::cout << "factorial(5) = " << factorial(5) << ", fib(10) = " << fib(10) << "\n";
    return 0;
}
