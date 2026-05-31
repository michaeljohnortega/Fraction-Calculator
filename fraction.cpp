/**
  MICHAEL JOHN ORTEGA
  ENGG 31-AB
  PROJECT 1: FRACTION CALCULATOR
  Created: August 23, 2024
**/

#include <iostream>
#include <sstream>
#include <string>
#include "fraction.h"

fraction::fraction()
{
  numerator = 0;
  denominator = 1;
}

fraction::fraction(int n, int d)
{
  if(d == 0)
  {
    throw invalid_argument("undefined");
  }
  numerator = n;
  denominator = d;
  simplify();
}

/** Function to get GCD **/
int gcd(int num, int den)
{
  while (num % den != 0)
  {
    int previous_num = num;
    int previous_den = den;
    num = previous_den;
    den = previous_num % previous_den;
  }
  return den;
}

/** Function to simplify fraction to lowest terms **/
void fraction::simplify()
{
  int greatest_common_divisor = gcd(numerator, denominator);
  numerator /= greatest_common_divisor;
  denominator /= greatest_common_divisor;

  if(denominator < 0)
  {
    numerator *= -1;
    denominator *= -1;
  }
}

/** Overloading the = (assignment) operator **/
fraction& fraction::operator=(const fraction& f)
{
  numerator = f.numerator;
  denominator = f.denominator;
  return *this;
}

/** Overloading the + operator **/
fraction fraction::operator+(const fraction& f) const
{
  fraction frc;
  frc.numerator = (numerator * f.denominator) 
    + (f.numerator * denominator);
  frc.denominator = denominator * f.denominator;
  frc.simplify();
  return frc;
}

/** Overloading the - operator **/
fraction fraction::operator-(const fraction& f) const
{
  fraction frc;
  frc.numerator = (numerator * f.denominator) 
    - (f.numerator * denominator);
  frc.denominator = denominator * f.denominator;
  frc.simplify();
  return frc;
}

/** Overloading the * operator **/
fraction fraction::operator*(const fraction& f) const
{
  fraction frc;
  frc.numerator = numerator * f.numerator;
  frc.denominator = denominator * f.denominator;
  frc.simplify();
  return frc;
}

/** Overloading the / operator **/
fraction fraction::operator/(const fraction& f) const
{  
  if(denominator == 0 || f.denominator == 0 || f.numerator == 0)
  {
    throw invalid_argument("undefined");
  }

  fraction frc;
  frc.numerator = numerator * f.denominator;
  frc.denominator = denominator * f.numerator;
  frc.simplify();
  return frc;
}

/** Overloading the << operator **/
ostream& operator<<(ostream& out, const fraction& f)
{
  if(f.denominator == 1)
  {
    out << f.numerator;
  }
  else
  {
    out << f.numerator << "/" << f.denominator;
  }
  return out;
}

/** Overloading the >> operator **/
istream& operator>>(istream& in, fraction& f)
{
  in >> f.numerator >> f.denominator;
  f.simplify();
  return in;
}

/** Function to check user input **/
void fraction_calculator::process_user_input()
{
  string input;
  
  while(true)
  {
    cout << "\nInput new fraction value (or type 'exit' to quit): ";
    getline(cin, input);

    if (input == "exit")
    {
      break;
    }

    bool valid = false;
    if (input[0] == 'a' || input[0] == 'A') 
    {
      valid = set_to_a_or_b(input);
    }
    else if (input[0] == 'b' || input[0] == 'B') 
    {
      valid = set_to_a_or_b(input);
    } 
    else 
    {
      cout << "\nInput only fraction 'a' or 'b' followed"
        " by its value OR 'exit'." << endl;
    }

    if (valid) 
    {
      show_fractions();
    } 
    else 
    {
      cout << "Failed to update fraction. Try again." << endl;
    }
  }
}

/** Function to show fractions **/
void fraction_calculator::show_fractions()
{
  cout << "\nFraction a = " << a << endl;
  cout << "Fraction b = " << b << "\n\n";

  fraction add;
  add = a + b;
  cout << "a + b = " << add << endl;

  fraction subtract;
  subtract = a - b;
  cout << "a - b = " << subtract << endl;

  fraction multiply;
  multiply = a * b;
  cout << "a * b = " << multiply << endl;

  try 
  {
    fraction divide = a / b;
    cout << "a / b = " << divide << endl;
  } 
  catch (invalid_argument& e) 
  {
    cout << "a / b = " << e.what() << endl;
  }

}

/** function to update fraction a or b **/
bool fraction_calculator::set_to_a_or_b(const string& input)
{
  stringstream ss(input);
  char fraction_name;
  char equal_sign;
  int numerator;
  int denominator = 1;

  ss >> fraction_name;

  if(ss.peek() == ' ')
  {
    ss.ignore();
  }

  if (ss.peek() == '=') 
  {
    ss >> equal_sign;
  }
      
  if(ss.peek() == ' ')
  {
    ss.ignore();
  }

  ss >> numerator;
    
  if (ss.peek() == '/')
  {
    ss.ignore();
    ss >> denominator;
  }

  if ((fraction_name == 'a' || fraction_name == 'A') 
    && denominator != 0)
  {
    a = fraction(numerator, denominator);
    return true;
  }
  else if((fraction_name == 'b' || fraction_name == 'B')
     && denominator != 0)
  {
    b = fraction(numerator, denominator);
    return true;
  }
  return false;
}