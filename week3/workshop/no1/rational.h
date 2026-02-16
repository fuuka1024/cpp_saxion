#ifndef INCLUDED_RATIONAL_HPP
#define INCLUDED_RATIONAL_HPP

#include <string>

class Rational {
public:
  /* Constructors */
  // Bunsi, Bunbo
  Rational();                 // default
  Rational(int num, int den); // target
  Rational(int num);          // delegate
  Rational(std::string str);  // delegate

  /* Accessors */
  int num() const;
  int den() const;
  std::string str() const;

  bool is_pos() const;
  bool is_neg() const;
  bool is_inf() const;
  bool is_nan() const;

  /* Modifiers */
  void set(int num, int den);
  void str(std::string s);

private:
  int num_; // Bunshi
  int den_; // Bunbo
};

#endif