#include "rational.h"

Rational::Rational(int num, int den) : num_{num}, den_{den} {
  if (den_ == 0) {
    // dealing with when denominator is zero
  }
}

Rational::Rational() : Rational{0, 1} {}

Rational::Rational(int num) : Rational{num, 1} {}

// I need to deal with the string input ig..
Rational::Rational(std::string str) {}