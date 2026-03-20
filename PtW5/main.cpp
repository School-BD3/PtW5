#include <iostream>
#include <vector>
#include <iomanip>
#include <cmath>
using namespace std;

int main() {
    int n;

    cout << "Enter number of values (1-20): ";
    while (!(cin >> n) || n < 1 || n > 20) {
        cin.clear();
        cin.ignore(10000, '\n');
        cout << "Invalid input. Enter number between 1 and 20: ";
    }

    vector<double> x(n);
    vector<int> freq(n);

    cout << "\nEnter x values:\n";
    for (int i = 0; i < n; i++) {
        cout << "x[" << i << "]: ";
        while (!(cin >> x[i])) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter a number: ";
        }
    }

    cout << "\nEnter frequencies:\n";
    int total = 0;
    for (int i = 0; i < n; i++) {
        cout << "n[" << i << "]: ";
        while (!(cin >> freq[i]) || freq[i] < 0) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input. Enter non-negative integer: ";
        }
        total += freq[i];
    }

    if (total == 0) {
        cout << "Error: total frequency cannot be zero.\n";
        return 0;
    }

    vector<double> p(n), F(n);

    for (int i = 0; i < n; i++) {
        p[i] = (double)freq[i] / total;
    }

    F[0] = p[0];
    for (int i = 1; i < n; i++) {
        F[i] = F[i - 1] + p[i];
    }

    double mean = 0;
    for (int i = 0; i < n; i++) {
        mean += x[i] * freq[i];
    }
    mean /= total;

    double variance = 0;
    for (int i = 0; i < n; i++) {
        variance += freq[i] * pow(x[i] - mean, 2);
    }
    variance /= (total - 1);

    cout << fixed << setprecision(4);

    cout << "\nResults:\n";

    cout << "\nEmpirical distribution function:\n";
    cout << "x\tp\tF(x)\n";
    for (int i = 0; i < n; i++) {
        cout << x[i] << "\t" << p[i] << "\t" << F[i] << endl;
    }

    cout << "\nMean = " << mean << endl;
    cout << "Unbiased variance = " << variance << endl;
    cout << "Standard deviation = " << sqrt(variance) << endl;

    return 0;
}