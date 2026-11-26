
#include <iostream>
#include <vector>
#include <cmath>
#include <stdexcept>
using namespace std;


template <typename T>
vector<T> operator+(const vector<T>& a, const vector<T>& b) {
    if (a.size() != b.size())
        throw invalid_argument("Different sizes");

    vector<T> result(a.size());

    for (size_t i = 0; i < a.size(); ++i) {
        result[i] = a[i] + b[i];
    }

    return result;
}

template <typename T>
vector<T> operator*(const T& k, const vector<T>& v) {
    vector<T> result(v.size());

    for (size_t i = 0; i < v.size(); ++i) {
        result[i] = k * v[i];
    }

    return result;
}


template <typename T>
ostream& operator<<(ostream& os, const vector<T>& v) {
    os << "[";

    for (size_t i = 0; i < v.size(); ++i) {
        os << v[i];

        if (i + 1 < v.size())
            os << ", ";
    }

    os << "]";
    return os;
}


template <typename T>
bool equalVectors(const vector<T>& a, const vector<T>& b) {
    if (a.size() != b.size())
        return false;

    for (size_t i = 0; i < a.size(); ++i) {
        if (a[i] != b[i])
            return false;
    }

    return true;
}


template <typename T>
double norm(const vector<T>& v) {
    double sum = 0.0;

    for (size_t i = 0; i < v.size(); ++i) {
        double x = static_cast<double>(v[i]);
        sum += x * x;
    }

    return sqrt(sum);
}

int main() {
    vector<double> a = {1.0, 2.0, 3.0};
    vector<double> b = {4.0, 5.0, 6.0};

    vector<double> c = operator+(a, b);
    vector<double> d = operator*(2.0, a);

    cout << "a + b = " << c << "\n";
    cout << "2 * a = " << d << "\n";

    cout << "a == b: " << equalVectors(a, b) << "\n";
    cout << "a == a: " << equalVectors(a, a) << "\n";

    cout << "norm(a) = " << norm(a) << "\n";
}
