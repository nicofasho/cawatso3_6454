#include "BigInteger.hpp"
#include "StringHelper.hpp"

BigInteger::BigInteger() {
    sign = true;
    integerPart.push_back(0);
}

BigInteger::BigInteger(const bool sign,
                 const vector<unsigned int>& intPart) {
    this->sign = sign;
    for (unsigned int i=0; i<intPart.size(); i++)
        integerPart.push_back(intPart[i]);
}

BigInteger::BigInteger(string sNum) {
    // default sign is positive
    sign = true;
    string& intString = sNum;
    // starting from the ones digit of the integer part ( tokens[0]), convert
    // each digit to an unsigned int and push it into the "integerPart" vector
    for (int i=intString.size()-1; i>=0; i--)
    {
        string digitAsString = intString.substr(i,1);
        if ( digitAsString == "-") {
            sign = false;
        }
        else if (isNumeric(digitAsString))
        {
            integerPart.push_back( stringToInt(digitAsString) );
        }
    }

}

BigInteger::BigInteger(const BigInteger& rhs) {
    this->sign = rhs.getSign();
    vector<unsigned int> intPart = rhs.getIntegerPart();
    for (unsigned int i=0; i<intPart.size(); i++)
        integerPart.push_back(intPart[i]);
}

// destructor - I'm not "new"ing anything in here so does nothing
BigInteger::~BigInteger() {

}


void BigInteger::setIntegerPart(const vector<unsigned int>& digits) {
    integerPart.resize(0);
    for (int i=0; i<digits.size(); i++) {
        integerPart.push_back(digits[i]);
    }
}

void BigInteger::setSign(const bool& positive){
    sign = positive;
}

int BigInteger::getNumIntegerDigits() const {
    return integerPart.size();
}

vector<unsigned int> BigInteger::getIntegerPart() const {
    return integerPart;
}

bool BigInteger::getSign() const {
    return sign;
}

BigInteger BigInteger::operator+ ( const BigInteger& rhs ) const {
    bool sign = true;
    vector<unsigned int> digits;
    digits.push_back(7);
    digits.push_back(3);
    digits.push_back(3);
    digits.push_back(1);

    // Implement this!

    return BigInteger(sign, digits);
} // end operator +

/*
BigInteger BigInteger::operator- ( const BigInteger& rhs ) const {

} // end operator -
*/

/*
BigInteger BigInteger::operator* ( const BigInteger& rhs ) const {


} // end operator *
*/

/*
BigInteger BigInteger::operator/ ( const BigInteger& rhs ) const {

} // end operator /

*/

BigInteger BigInteger::operator- () const {

    BigInteger oppositeSignPoint(!sign, integerPart);
    return oppositeSignPoint;

} // end unary minus operator


/**
   Overloaded stream redirection operator
   @param[in]     _os a reference to the target output stream
   @param[in]     _s a reference to the target point
   @returns       a reference to the target output stream for chaining purpo    ses
 */


ostream& operator<< ( ostream& _os, const BigInteger& _s )
{
    if (!(_s.getSign()))
         _os << "-";
    else
         _os << "+";

    vector<unsigned int> integerPart = _s.getIntegerPart();
    for (int i=integerPart.size()-1; i>=0; i--)
        _os << integerPart[i];
    return _os;
}

