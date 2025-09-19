#include <iostream>
#include <vector>
#include <cstdint>
#include <stdexcept>
using namespace std;

int64_t egcd(int64_t a, int64_t b, int64_t &x, int64_t &y) {
    x = 1, y = 0;
    int64_t x1 = 0, y1 = 1;
    int64_t a0 = a, b0 = b;
    while (b0 != 0) {
        int64_t q = a0 / b0;
        int64_t t = a0 - q * b0;
        a0 = b0;
        b0 = t;
        t = x - q * x1;
        x = x1;
        x1 = t;
        t = y - q * y1;
        y = y1;
        y1 = t;
    }
    return a0;
}

uint64_t mod_inverse(uint64_t a, uint64_t m) {
    int64_t x, y;
    int64_t g = egcd(a, m, x, y);
    if (g != 1) throw runtime_error("No modular inverse exists");
    x %= m;
    if (x < 0) x += m;
    return static_cast<uint64_t>(x);
}

struct Point {
    int x, y;
    bool inf{true};
    Point() : x(0), y(0), inf(true) {}
    Point(int a, int b) : x(a), y(b), inf(false) {}
    static Point Infinity() { return Point(); }
    bool operator==(const Point &other) const {
        return inf == other.inf && x == other.x && y == other.y;
    }
    bool is_infinity() const { return inf; }
};

int modul(int a, int b) {
    int r = a % b;
    if (r < 0) r += b;
    return r;
}

class ECC_Calc {
public:
    int a, b, p;
private:
    vector<Point> points;
    vector<int> right_side;
    vector<int> left_side;
public:
    void GenPoints();
    Point Addition(int num1, int num2);
    void PrintPoints();
};

void ECC_Calc::PrintPoints() {
    int i = 0;
    for (auto point : points) {
        cout << i << ") " << point.x << " " << point.y << endl;
        i++;
    }
}

void ECC_Calc::GenPoints() {
    left_side.clear();
    right_side.clear();
    points.clear();
    for (int i = 0; i < p; i++) {
        left_side.push_back((i * i) % p);
        right_side.push_back((i * i * i + a * i + b) % p);
    }
    for (int i = 0; i < p; i++) {
        for (int j = 0; j < p; j++) {
            if (left_side[i] == right_side[j]) {
                points.push_back(Point(j, i));
            }
        }
    }
}

Point ECC_Calc::Addition(int num1, int num2) {
    Point r = points[num1];
    Point q = points[num2];
    if (r.is_infinity()) return q;
    if (q.is_infinity()) return r;
    if (r == q) {
        if (r.y == 0) return Point();
        int numerator = modul(3 * r.x * r.x + a, p);
        int denominator = modul(2 * r.y, p);
        int lambda = modul(numerator * mod_inverse(denominator, p), p);
        int res_x = modul(lambda * lambda - 2 * r.x, p);
        int res_y = modul(lambda * (r.x - res_x) - r.y, p);
        return Point(res_x, res_y);
    } else if (r.x == q.x && r.y != q.y) {
        return Point();
    } else {
        int numerator = modul(r.y - q.y, p);
        int denominator = modul(r.x - q.x, p);
        int lambda = modul(numerator * mod_inverse(denominator, p), p);
        int res_x = modul(lambda * lambda - r.x - q.x, p);
        int res_y = modul(lambda * (r.x - res_x) - r.y, p);
        return Point(res_x, res_y);
    }
    return Point();
}

int main() {
    int a, b, p;
    cin >> a >> b >> p;
    while ((4 * a * a * a + 27 * b * b) % p == 0) {
        cout << "This curve is singular, enter other parameters (a, b, p): ";
        cin >> a >> b >> p;
    }
    ECC_Calc calculator;
    calculator.a = a;
    calculator.b = b;
    calculator.p = p;
    calculator.GenPoints();
    cout << "Generated points on curve:" << endl;
    calculator.PrintPoints();
    int point1_number, point2_number;
    cout << "Enter numbers of points to add: ";
    cin >> point1_number >> point2_number;
    Point result = calculator.Addition(point1_number, point2_number);
    if (result.is_infinity()) {
        cout << "Result: Point at Infinity" << endl;
    } else {
        cout << "Result: (" << result.x << ", " << result.y << ")" << endl;
    }
}