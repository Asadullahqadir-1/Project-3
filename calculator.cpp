// A calculator for the terminal: arithmetic, sine, cosine and tangent, square roots, powers and logarithms.
#include <cmath>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

using namespace std;

const double PI = acos(-1.0);

// Asks again until a number is typed. Stops the program when there is no more input.
double readNumber(const string& question) {
    double number;
    while (true) {
        cout << question;
        if (cin >> number) {
            return number;
        }
        if (cin.eof()) {
            throw runtime_error("No more input.");
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Please type a number.\n";
    }
}

int readChoice(const string& menu, int smallest, int largest) {
    cout << menu;
    while (true) {
        const double choice = readNumber("Your choice: ");
        if (choice >= smallest && choice <= largest && choice == floor(choice)) {
            return static_cast<int>(choice);
        }
        cout << "Choose a number from " << smallest << " to " << largest << ".\n";
    }
}

double arithmetic() {
    const int op = readChoice("\n[1] Addition\n[2] Subtraction\n[3] Product\n[4] Division\n", 1, 4);
    const double a = readNumber("Enter first number: ");
    const double b = readNumber("Enter second number: ");
    switch (op) {
        case 1: return a + b;
        case 2: return a - b;
        case 3: return a * b;
        default:
            if (b == 0) {
                throw invalid_argument("You cannot divide by zero.");
            }
            return a / b;
    }
}

double trigonometric() {
    const int op = readChoice("\n[1] Sine\n[2] Cosine\n[3] Tangent\n", 1, 3);
    const double radians = readNumber("Enter the angle in degrees: ") * PI / 180;
    if (op == 3 && abs(cos(radians)) < 1e-15) {
        throw invalid_argument("The tangent of that angle has no value.");
    }
    const double result = op == 1 ? sin(radians) : op == 2 ? cos(radians) : tan(radians);
    return abs(result) < 1e-15 ? 0 : result; // pi is not exact, so cos(90) comes out as 0.00000000000000006
}

double exponential() {
    const double base = readNumber("Enter base: ");
    const double exponent = readNumber("Enter exponent: ");
    const double result = pow(base, exponent);
    if (!isfinite(result)) {
        throw invalid_argument("That power has no answer, or it is too large.");
    }
    return result;
}

double squareRoot() {
    const double value = readNumber("Enter the number: ");
    if (value < 0) {
        throw invalid_argument("A negative number has no real square root.");
    }
    return sqrt(value);
}

double logarithmic() {
    const double value = readNumber("Enter the value for the natural log (base e): ");
    if (value <= 0) {
        throw invalid_argument("A logarithm needs a number above zero.");
    }
    return log(value);
}

int main() {
    cout.precision(10);
    cout << "Advanced Calculator\n";
    try {
        while (true) {
            const int choice = readChoice(
                "\n[1] Arithmetic\n[2] Trigonometric\n[3] Exponential\n[4] Logarithmic\n[5] Square root\n[0] Exit\n", 0, 5);
            if (choice == 0) {
                break;
            }
            try {
                double result = 0;
                switch (choice) {
                    case 1: result = arithmetic(); break;
                    case 2: result = trigonometric(); break;
                    case 3: result = exponential(); break;
                    case 4: result = logarithmic(); break;
                    case 5: result = squareRoot(); break;
                }
                cout << "Result: " << result << "\n";
            } catch (const invalid_argument& problem) {
                cout << problem.what() << "\n";
            }
        }
    } catch (const runtime_error&) {
        cout << "\n";
    }
    cout << "Goodbye.\n";
    return 0;
}
