/**
  MICHAEL JOHN ORTEGA
  ENGG 31-AB
  PROJECT 1: FRACTION CALCULATOR
  Created: August 23, 2024
**/

#ifndef FRACTION_H_INCLUDED
#define FRACTION_H_INCLUDED
#include <iostream>
#include <string>

using namespace std;

class fraction
{
  private:
    int numerator;
    int denominator;

  public:
    fraction();
    fraction(int n, int d);

    fraction& operator=(const fraction& f);
    fraction operator+(const fraction& f) const;
    fraction operator-(const fraction& f) const;
    fraction operator*(const fraction& f) const;
    fraction operator/(const fraction& f) const;

    void simplify();

    friend ostream& operator<<(ostream& out, const fraction& f);
    friend istream& operator>>(istream& in, fraction& f);
};

class fraction_calculator
{
  private:
    fraction a;
    fraction b;

  public:
    void process_user_input();
    void show_fractions();
    bool set_to_a_or_b(const string& input);
};

#endif // FRACTION_H_INCLUDED
