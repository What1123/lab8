#include <iostream>
#include <stdexcept>

class Pair {
public:
    Pair(int first = 0, int second = 0) : first_(first), second_(second) {}
    virtual ~Pair() = default;

    int first() const { return first_; }
    int second() const { return second_; }
    void setFirst(int value) { first_ = value; }
    void setSecond(int value) { second_ = value; }
    void set(int first, int second) { first_ = first; second_ = second; }

    virtual int compareTo(const Pair& other) const {
        if (first_ != other.first_) return first_ > other.first_ ? 1 : -1;
        if (second_ != other.second_) return second_ > other.second_ ? 1 : -1;
        return 0;
    }

    bool operator==(const Pair& o) const { return compareTo(o) == 0; }
    bool operator!=(const Pair& o) const { return compareTo(o) != 0; }
    bool operator<(const Pair& o) const { return compareTo(o) < 0; }
    bool operator>(const Pair& o) const { return compareTo(o) > 0; }
    bool operator<=(const Pair& o) const { return compareTo(o) <= 0; }
    bool operator>=(const Pair& o) const { return compareTo(o) >= 0; }

    virtual void print(std::ostream& os) const {
        os << "(" << first_ << ", " << second_ << ")";
    }

protected:
    int first_;
    int second_;
};

class Fraction : public Pair {
public:
    Fraction(int whole, double fraction) : Pair(whole, 0), fraction_(fraction) {
        if (fraction < 0.0 || fraction >= 1.0) {
            throw std::invalid_argument("Дробова частина має бути в діапазоні [0, 1)");
        }
    }

    int whole() const { return first_; }
    double fraction() const { return fraction_; }

    int compareTo(const Pair& other) const override {
        if (first_ != other.first()) return first_ > other.first() ? 1 : -1;
        const Fraction* f = dynamic_cast<const Fraction*>(&other);
        double otherFraction = f ? f->fraction_ : 0.0;
        if (fraction_ != otherFraction) return fraction_ > otherFraction ? 1 : -1;
        return 0;
    }

    void print(std::ostream& os) const override {
        os << whole() << " + " << fraction_;
    }

private:
    double fraction_;
};

std::ostream& operator<<(std::ostream& os, const Pair& p) {
    p.print(os);
    return os;
}

Pair larger(Pair a, Pair b) {
    return a >= b ? a : b;
}

Pair describe(Pair p) {
    std::cout << "  функція отримала базовий об'єкт: " << p << "\n";
    return p;
}

int main() {
    std::cout << "Лабораторна робота № 8, варіант 22 (варіант 2 з методички): клас Pair і Fraction\n\n";

    Pair p1(3, 5);
    Pair p2(3, 4);
    Pair p3(4, 1);
    std::cout << "Порівняння пар:\n";
    std::cout << "  " << p1 << " > " << p2 << " : " << (p1 > p2 ? "так" : "ні") << "\n";
    std::cout << "  " << p1 << " < " << p3 << " : " << (p1 < p3 ? "так" : "ні") << "\n";
    std::cout << "  " << p1 << " == (3, 5) : " << (p1 == Pair(3, 5) ? "так" : "ні") << "\n";
    std::cout << "  " << p1 << " != " << p2 << " : " << (p1 != p2 ? "так" : "ні") << "\n";
    std::cout << "  " << p2 << " <= " << p1 << " : " << (p2 <= p1 ? "так" : "ні") << "\n";
    std::cout << "  " << p3 << " >= " << p1 << " : " << (p3 >= p1 ? "так" : "ні") << "\n";

    p2.set(3, 9);
    std::cout << "\nПісля зміни полів p2 = " << p2 << ", p2 > p1: " << (p2 > p1 ? "так" : "ні") << "\n";

    std::cout << "\nДроби (Fraction успадковує Pair):\n";
    Fraction f1(2, 0.75);
    Fraction f2(2, 0.5);
    Fraction f3(2, 0.75);
    std::cout << "  " << f1 << " > " << f2 << " : " << (f1 > f2 ? "так" : "ні") << "\n";
    std::cout << "  " << f1 << " == " << f3 << " : " << (f1 == f3 ? "так" : "ні") << "\n";
    std::cout << "  " << f2 << " < " << f1 << " : " << (f2 < f1 ? "так" : "ні") << "\n";
    std::cout << "  " << f1 << " >= " << f2 << " : " << (f1 >= f2 ? "так" : "ні") << "\n";

    std::cout << "\nПринцип підстановки:\n";
    Pair big = larger(p1, f1);
    std::cout << "  larger(Pair(3,5), Fraction(2,0.75)) повернуло базовий об'єкт: " << big << "\n";
    Pair passed = describe(f1);
    std::cout << "  повернуто з describe: " << passed << "\n";

    std::cout << "\nПеревірка винятку: ";
    try {
        Fraction bad(1, 1.2);
        std::cout << "не очікувалося\n";
    } catch (const std::invalid_argument& e) {
        std::cout << "перехоплено: " << e.what() << "\n";
    }
    return 0;
}
