#include <iostream>
using namespace std;

namespace Math {
    namespace Algebra {

        class Fraction {
        private:
            int numerator;
            int denominator;

        public:
            Fraction(int n = 0, int d = 1) {
                numerator = n;
                denominator = (d != 0) ? d : 1;
            }

            void print() const {
                cout << numerator << "/" << denominator << endl;
            }

            Fraction add(const Fraction& other) {
                return Fraction(
                    numerator * other.denominator + other.numerator * denominator,
                    denominator * other.denominator
                );
            }
        };

    }
}

namespace Math {
    namespace Geometry {

        class Point2D {
        protected:
            double x, y;

        public:
            Point2D(double x = 0, double y = 0) : x(x), y(y) {}

            void print() const {
                cout << "Point2D(" << x << ", " << y << ")" << endl;
            }
        };

        class Point3D : public Point2D {
        private:
            double z;

        public:
            Point3D(double x = 0, double y = 0, double z = 0)
                : Point2D(x, y), z(z) {
            }

            void print() const {
                cout << "Point3D(" << x << ", " << y << ", " << z << ")" << endl;
            }
        };

    }
}

int main() {

    Math::Algebra::Fraction f1(1, 2);
    Math::Algebra::Fraction f2(3, 4);

    auto result = f1.add(f2);

    cout << "Fractions:" << endl;
    f1.print();
    f2.print();
    cout << "Sum: ";
    result.print();

    cout << endl;

    Math::Geometry::Point2D p2(5, 10);
    Math::Geometry::Point3D p3(1, 2, 3);

    cout << "Points:" << endl;
    p2.print();
    p3.print();

    return 0;
}