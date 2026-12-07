#include <iostream>
#include <array>
#include <cmath>
#include <limits>
#include <sstream>
#include <string>
using namespace std;
const int HISTORY_SIZE = 5;
const int OP_COUNT = 8;
struct Record {
    string expression;
    double result;
};
array<Record, HISTORY_SIZE> history;
int historyCount = 0;
const array<string, OP_COUNT> OP_SYMBOLS = {"", "+", "-", "*", "/", "^", "sqrt", "%"};
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
int readInt(const string& prompt, int minValue, int maxValue) {
    int x;
    while (true) {
        cout << prompt;
        if (cin >> x && x >= minValue && x <= maxValue) {
            return x;
        }
        cout << "Қате: " << minValue << " мен " << maxValue
             << " аралығындағы бүтін сан енгізіңіз!" << endl;
        clearInput();
    }
}
double readNumber(const string& prompt) {
    double x;
    while (true) {
        cout << prompt;
        if (cin >> x) {
            return x;
        }
        cout << "Қате: сан енгізіңіз!" << endl;
        clearInput();
    }
}
void printMenu() {
    cout << "\n===== КАЛЬКУЛЯТОР =====" << endl;
    cout << "1 - Қосу (a + b)" << endl;
    cout << "2 - Азайту (a - b)" << endl;
    cout << "3 - Көбейту (a * b)" << endl;
    cout << "4 - Бөлу (a / b)" << endl;
    cout << "5 - Дәреже (a ^ b)" << endl;
    cout << "6 - Квадрат түбір (sqrt a)" << endl;
    cout << "7 - Пайыз (a санының b пайызы)" << endl;
    cout << "8 - Есептеулер тарихы" << endl;
    cout << "0 - Шығу" << endl;
}
bool calculate(int op, double a, double b, double& result, string& error) {
    switch (op) {
    case 1:
        result = a + b;
        return true;
    case 2:
        result = a - b;
        return true;
    case 3:
        result = a * b;
        return true;
    case 4:
        if (fabs(b) < 1e-12) {
            error = "нөлге бөлуге болмайды";
            return false;
        }
        result = a / b;
        return true;
    case 5:
        result = pow(a, b);
        if (isnan(result) || isinf(result)) {
            error = "дәрежені есептеу мүмкін емес";
            return false;
        }
        return true;
    case 6:
        if (a < 0) {
            error = "теріс саннан түбір алуға болмайды";
            return false;
        }
        result = sqrt(a);
        return true;
    case 7:
        result = a * b / 100;
        return true;
    default:
        error = "белгісіз амал";
        return false;
    }
}
string makeExpression(int op, double a, double b) {
    ostringstream out;
    if (op == 6) {
        out << "sqrt(" << a << ")";
    } else if (op == 7) {
        out << b << "% of " << a;
    } else {
        out << a << " " << OP_SYMBOLS[op] << " " << b;
    }
    return out.str();
}
void addToHistory(const string& expression, double result) {
    if (historyCount == HISTORY_SIZE) {
        for (int i = 1; i < HISTORY_SIZE; i++) {
            history[i - 1] = history[i];
        }
        historyCount--;
    }
    history[historyCount].expression = expression;
    history[historyCount].result = result;
    historyCount++;
}
void showHistory() {
    if (historyCount == 0) {
        cout << "Тарих бос." << endl;
        return;
    }
    cout << "--- Соңғы есептеулер ---" << endl;
    for (int i = 0; i < historyCount; i++) {
        cout << i + 1 << ") " << history[i].expression
             << " = " << history[i].result << endl;
    }
}
int main() {
    cout.precision(10);
    int choice;
    do {
        printMenu();
        choice = readInt("Амалды таңдаңыз: ", 0, 8);
        if (choice == 0) {
            cout << "Бағдарлама аяқталды." << endl;
        } else if (choice == 8) {
            showHistory();
        } else {
            double a = readNumber("a = ");
            double b = 0;
            if (choice != 6) {
                b = readNumber("b = ");
            }
            double result;
            string error;
            if (calculate(choice, a, b, result, error)) {
                cout << "Нәтиже: " << result << endl;
                addToHistory(makeExpression(choice, a, b), result);
            } else {
                cout << "Қате: " << error << "!" << endl;
            }
        }
    } while (choice != 0);
    return 0;
}
