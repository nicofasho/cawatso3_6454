/*
*        a crude, rudimentary implementation of Big Integer
*        in C++
*
*        Author:  Christopher M. Summa
*        Version:  0.10
*
*        For a MUCH more robust version , see the GMP library at
*        https://gmplib.org
*
*/

#include <vector>
#include <iostream>
#include <string>

#ifndef BIGINTEGER
#define BIGINTEGER

using namespace std;

class BigInteger {

    public:

        BigInteger();
        BigInteger(const bool sign,
                   const vector<unsigned int>& intPart);
        BigInteger(string stringizedNum); 
        BigInteger(const BigInteger& rhs);
    
        ~BigInteger();
    
        void setIntegerPart(const vector<unsigned int>& digits);
    
        void setSign(const bool& positive);
    
        vector<unsigned int> getIntegerPart() const;
        int  getNumIntegerDigits() const;
    
        bool getSign() const;

        vector<unsigned int> addDigits(const BigInteger &lhs, const BigInteger &rhs, int lhPos, int rhPos) const;
        vector<unsigned int> subtractDigits(const BigInteger &lhs, const BigInteger &rhs, int lhPos, int rhPos) const;
        bool compareMagnitude(const vector<unsigned int> &lhs, const vector<unsigned int> &rhs, int lhPos, int rhPos) const;
    
        // overloaded operators
        BigInteger operator+ ( const BigInteger& rhs ) const;
        BigInteger operator- ( const BigInteger& rhs ) const;
        BigInteger operator* ( const BigInteger& rhs ) const ;
        BigInteger operator/ ( const BigInteger& rhs ) const ;
    
        // destructor
        BigInteger operator- () const ;

    // instance variables
    private:

        vector<unsigned int> integerPart; // index 0 is the ones digit, 1 is the 10s, etc.
                                          // i.e. indices increase moving left from the decimal
        bool sign;

    
};  // semicolon at end of header file

// overloading the << operator for easy output
// this needs to be declared OUTSIDE the class header brackets
ostream& operator<< ( ostream& _os, const BigInteger& _s );
#endif
