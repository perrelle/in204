#include <iostream>
#include <vector>

// Basic version for a sum of integers in a vector

int sum1(std::vector<int> vector) {
  int sum = 0;

  for (auto x : vector) {
    sum += x;
  }

  return sum;
}

// Version for a sum of numbers of type T in a vector

template <typename T>
T sum2(std::vector<T> vector) {
  T sum = 0;

  for (auto x : vector) {
    sum = sum + x;
  }

  return sum;
}

// Same as previous version but with a contract

template <typename T>
concept summable = requires (T x, T y) {
  { x + y } -> std::convertible_to<T>;
  { T(0) };
};

template <summable T> requires summable<T>
T sum3(std::vector<T> vector) requires summable<T> {
  T sum(0);

  for (auto x : vector) {
    sum = sum + x;
  }

  return sum;
}


// Same as previous version but with no concept

template <typename T>
  requires requires (T x, T y) { { x + y } -> std::convertible_to<T>; }
T sum4(std::vector<T> vector) {
  T sum(0);

  for (auto x : vector) {
    sum = sum + x;
  }

  return sum;
}
 

class Complex {
  private:
    double x, y;

  public:
    Complex(double x, double y) : x(x), y(y) {}
    Complex(int x) : x(x), y(0.0) {}

    friend Complex operator +(Complex const &c1, Complex const &c2) {
      return Complex(c1.x + c2.x, c1.y + c2.y);
    }

    friend std::ostream &operator <<(std::ostream &stream, Complex c) {
      if (c.x != 0.0) {
        stream << c.x;
        if (c.y > 0.0)
          stream << " + " << c.y << " i";
        else if (c.y > 0.0)
          stream << " - " << -c.y << " i";
      }
      else {
        stream << c.y << " i";
      }
      return stream;
    }
};


int main() {
  std::vector<int> v1 { 42, 6, 13, 6 };
  std::vector<Complex> v2 { Complex(1.0, 0.0), Complex(0.0, 1.0) };

  std::cout << "sum(v2) = " << sum2(v2) << std::endl;
}
