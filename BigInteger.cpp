#include "BigInteger.hpp"
#include "StringHelper.hpp"
#include <algorithm>

BigInteger::BigInteger()
{
    sign = true;
    integerPart.push_back(0);
}

BigInteger::BigInteger(const bool sign,
                       const vector<unsigned int> &intPart)
{
    this->sign = sign;
    for (unsigned int i = 0; i < intPart.size(); i++)
        integerPart.push_back(intPart[i]);
}

BigInteger::BigInteger(string sNum)
{
    // default sign is positive
    sign = true;
    string &intString = sNum;
    // starting from the ones digit of the integer part ( tokens[0]), convert
    // each digit to an unsigned int and push it into the "integerPart" vector
    for (int i = intString.size() - 1; i >= 0; i--)
    {
        string digitAsString = intString.substr(i, 1);
        if (digitAsString == "-")
        {
            sign = false;
        }
        else if (isNumeric(digitAsString))
        {
            integerPart.push_back(stringToInt(digitAsString));
        }
    }
}

BigInteger::BigInteger(const BigInteger &rhs)
{
    this->sign = rhs.getSign();
    vector<unsigned int> intPart = rhs.getIntegerPart();
    for (unsigned int i = 0; i < intPart.size(); i++)
        integerPart.push_back(intPart[i]);
}

// destructor - I'm not "new"ing anything in here so does nothing
BigInteger::~BigInteger()
{
}

void BigInteger::setIntegerPart(const vector<unsigned int> &digits)
{
    integerPart.resize(0);
    for (int i = 0; i < digits.size(); i++)
    {
        integerPart.push_back(digits[i]);
    }
}

void BigInteger::setSign(const bool &positive)
{
    sign = positive;
}

int BigInteger::getNumIntegerDigits() const
{
    return integerPart.size();
}

vector<unsigned int> BigInteger::getIntegerPart() const
{
    return integerPart;
}

bool BigInteger::getSign() const
{
    return sign;
}

vector<unsigned int> BigInteger::addDigits(const BigInteger &lhs, const BigInteger &rhs, int lhPos, int rhPos) const
{

    vector<unsigned int> digits;
    unsigned int carry = 0;

    // loop through both vectors until we are at the last digits
    while (lhPos < lhs.getNumIntegerDigits() || rhPos < rhs.getNumIntegerDigits())
    {
        // if we are at the end of one of the numbers, add 0 to the other side to preserve the digits.
        unsigned int lhs_digit = (lhPos < lhs.getNumIntegerDigits()) ? lhs.getIntegerPart()[lhPos] : 0;
        unsigned int rhs_digit = (rhPos < rhs.getNumIntegerDigits()) ? rhs.getIntegerPart()[rhPos] : 0;

        unsigned int sum = lhs_digit + rhs_digit + carry;

        // if the sum is greater than 9 then extract the digit
        digits.push_back(sum % 10);
        // if the sum is greater than 9, we get 1, otherwise 0
        carry = sum / 10;

        lhPos++;
        rhPos++;
    }

    // if we have a leftover carry digit, push it to the end of the result vector
    if (carry)
        digits.push_back(carry);

    return digits;
}

vector<unsigned int> BigInteger::subtractDigits(const BigInteger &lhs, const BigInteger &rhs, int lhPos, int rhPos) const
{
    vector<unsigned int> digits;
    int borrow = 0;

    // same as addition, loop through both vectors until we are at the last digits
    while (lhPos < lhs.getNumIntegerDigits() || rhPos < rhs.getNumIntegerDigits())
    {
        int lhs_digit = (lhPos < lhs.getNumIntegerDigits()) ? lhs.getIntegerPart()[lhPos] : 0;
        int rhs_digit = (rhPos < rhs.getNumIntegerDigits()) ? rhs.getIntegerPart()[rhPos] : 0;

        // subtract, account for if there is a borrowed 10 in the difference
        int diff = lhs_digit - rhs_digit - borrow;

        if (diff < 0)
        {
            // adjust the current difference so that we get the expected digit, account for the next borrowed digit
            diff += 10;
            borrow = 1;
        }
        else
        {
            // if the difference is > 0, we don't need to account for borrowed digits
            borrow = 0;
        }

        digits.push_back(diff);

        lhPos++;
        rhPos++;
    }

    while (digits.size() > 1 && digits.back() == 0)
    {
        digits.pop_back();
    }

    return digits;
}

bool BigInteger::compareMagnitude(const vector<unsigned int> &lhs_digits, const vector<unsigned int> &rhs_digits, int lhPos, int rhPos) const
{
    // first try to compare the amounts of digits to determine which term is greater,
    // and which sign this will end up as
    bool lhs_bigger = false;
    if (lhs_digits.size() > rhs_digits.size())
    {
        lhs_bigger = true;
    }
    else if (lhs_digits.size() < rhs_digits.size())
    {
        lhs_bigger = false;
    }
    else
    {
        // if the amount of digits is the same, then we must compare
        // digits one by one until we find a difference
        for (int i = lhs_digits.size() - 1; i >= 0; i--)
        {
            if (lhs_digits[i] > rhs_digits[i])
            {
                lhs_bigger = true;
                break;
            }
            else if (lhs_digits[i] < rhs_digits[i])
            {
                lhs_bigger = false;
                break;
            }
        }
    }
    return lhs_bigger;
}

BigInteger BigInteger::operator+(const BigInteger &rhs) const
{
    // We are using column-wise (grade school) addition

    // the case where both signs are the same, can do simple addition
    if (this->getSign() == rhs.getSign())
    {
        vector<unsigned int> digits = addDigits(*this, rhs, 0, 0);
        return BigInteger(this->getSign(), digits);
    }
    else
    {
        // signs are not equal
        vector<unsigned int> lhs_digits = this->getIntegerPart();
        vector<unsigned int> rhs_digits = rhs.getIntegerPart();

        // depending on which term is bigger, we do a subtraction and switch which term is left side, and which is right.
        vector<unsigned int> digits;

        bool lhs_bigger = compareMagnitude(lhs_digits, rhs_digits, 0, 0);

        if (lhs_bigger)
        {
            digits = subtractDigits(*this, rhs, 0, 0);
            return BigInteger(this->getSign(), digits);
        }
        else
        {
            digits = subtractDigits(rhs, *this, 0, 0);
            return BigInteger(rhs.getSign(), digits);
        }
    }
} // end operator +

BigInteger BigInteger::operator-(const BigInteger &rhs) const
{
    // This algorithm is similar to column-based (grade school) subtraction

    // first check the signs
    if (this->getSign() != rhs.getSign())
    {
        // if the signs are different, then it becomes addition
        vector<unsigned int> digits = addDigits(*this, rhs, 0, 0);
        return BigInteger(this->getSign(), digits);
    }
    else
    {
        // the signs are equal, we must compare magnitudes of the terms
        vector<unsigned int> lhs_digits = this->getIntegerPart();
        vector<unsigned int> rhs_digits = rhs.getIntegerPart();

        bool lhs_bigger = compareMagnitude(lhs_digits, rhs_digits, 0, 0);

        vector<unsigned int> digits;
        bool result_sign = true;
        if (lhs_bigger)
        {
            digits = subtractDigits(*this, rhs, 0, 0);
            result_sign = this->getSign();
        }
        else
        {
            digits = subtractDigits(rhs, *this, 0, 0);
            result_sign = !this->getSign();
        }

        return BigInteger(result_sign, digits);
    }
} // end operator -

BigInteger BigInteger::operator*(const BigInteger &rhs) const
{
    // We are going to multiply every digit to every other digit,
    // making sure to accumulate carryover at the right indices

    vector<unsigned int> lhs_digits = this->getIntegerPart();
    vector<unsigned int> rhs_digits = rhs.getIntegerPart();

    // The max size of the result is the sum of the size of the operands
    // some examples: 50 * 50 = 2500 which is 4 digits, 99*99 = 9801 which is also 4 digits
    // 9 * 999 = 8991 and 4 digits
    // so we initialize the result vector with the calculated amount of digits as 0s
    vector<unsigned int> digits(this->getNumIntegerDigits() + rhs.getNumIntegerDigits(), 0);

    // we will multiply every digit with each other, accumulating while accounting for the carry digits
    // which is why we pre-created the result vector
    for (int i = 0; i < this->getNumIntegerDigits(); i++)
    {

        int carry = 0;

        for (int j = 0; j < rhs.getNumIntegerDigits(); j++)
        {
            unsigned int product = lhs_digits[i] * rhs_digits[j] + digits[i + j] + carry;
            digits[i + j] = product % 10;
            carry = product / 10;
        }

        // we must properly propogate the carry before the next iteration of the outer loop
        if (carry)
        {
            digits[i + rhs.getNumIntegerDigits()] += carry;
        }
    }

    // remove leading zeros, [2,5,6,7,0,0] is possible because of the initialization
    while (digits.size() > 1 && digits.back() == 0)
    {
        digits.pop_back();
    }

    // the sign is positive if both operands have the same sign, negative if they differ
    bool result_sign = (this->getSign() == rhs.getSign());

    return BigInteger(result_sign, digits);

} // end operator *

BigInteger BigInteger::operator/(const BigInteger &rhs) const
{
    // this is an implementation of long division, which is much faster than
    // repeated subtraction

    // Edge cases
    // division by zero
    if (rhs.getNumIntegerDigits() == 1 && rhs.getIntegerPart().front() == 0)
    {
        throw runtime_error("Division by zero");
    }

    // if the dividend is smaller than the divisor, then return 0
    // this also covers if the dividend is 0
    if (!compareMagnitude(this->getIntegerPart(), rhs.getIntegerPart(), 0, 0))
    {
        return BigInteger("0");
    }

    vector<unsigned int> quotient_digits;
    vector<unsigned int> current;
    const vector<unsigned int> &dividend = this->getIntegerPart();
    const vector<unsigned int> &divisor = rhs.getIntegerPart();

    // loop starting with most significant digit
    for (int i = dividend.size() - 1; i >= 0; i--)
    {

        // add next digit to current number
        current.insert(current.begin(), dividend[i]);

        // remove leading zeroes
        while (current.size() > 1 && current.back() == 0)
        {
            current.pop_back();
        }

        // figure out how many times divisor goes into current dividend
        int count = 0;
        while (compareMagnitude(current, divisor, 0, 0) || (current.size() == divisor.size() && equal(current.begin(), current.end(), divisor.begin())))
        {
            vector<unsigned int> temp = subtractDigits(
                BigInteger(true, current),
                BigInteger(true, divisor), 0, 0);
            current = temp;
            count++;
        }

        quotient_digits.insert(quotient_digits.begin(), count);
    }

    while (quotient_digits.size() > 1 && quotient_digits.back() == 0) {
        quotient_digits.pop_back();
    }

    // the sign is positive if both operands have the same sign, negative if they differ
    bool result_sign = (this->getSign() == rhs.getSign());
    return BigInteger(result_sign, quotient_digits);

} // end operator /

BigInteger BigInteger::operator-() const
{

    BigInteger oppositeSignPoint(!sign, integerPart);
    return oppositeSignPoint;

} // end unary minus operator

/**
   Overloaded stream redirection operator
   @param[in]     _os a reference to the target output stream
   @param[in]     _s a reference to the target point
   @returns       a reference to the target output stream for chaining purpo    ses
 */

ostream &operator<<(ostream &_os, const BigInteger &_s)
{
    if (!(_s.getSign()))
        _os << "-";
    else
        _os << "+";

    vector<unsigned int> integerPart = _s.getIntegerPart();
    for (int i = integerPart.size() - 1; i >= 0; i--)
        _os << integerPart[i];
    return _os;
}

int main()
{
    BigInteger num1 = BigInteger("-23454");
    BigInteger num2 = BigInteger("9999");
    BigInteger num3 = BigInteger("777");
    BigInteger num4 = BigInteger("-88888");


    std::cout << "===== Testing Addition =====" << endl;
    std::cout << "-23454 + 9999 should equal -13455. The BigInteger sum is: " << num1 + num2 << endl;
    std::cout << "9999 + 777 should equal 10776. The BigInteger sum is: " << num2 + num3 << endl;
    std::cout << "-23454 + -88888 should equal -112342. The BigInteger sum is: " << num1 + num4 << endl << endl;

    std::cout << "===== Testing Multiplication =====" << endl;
    std::cout << "9999 * 777 should equal 7769223. The BigInteger product is: " << num2 * num3 << endl;
    std::cout << "9999 * -23454 should equal -234516546. The BigInteger product is: " << num2 * num1 << endl;
    std::cout << "-23454 * -88888 should equal 2084779152. The BigInteger product is: " << num1 * num4 << endl << endl;

    std::cout << "===== Testing Subtraction =====" << endl;
    std::cout << "9999 - 777 should equal 9222. The BigInteger difference is: " << num2 - num3 << endl;
    std::cout << "777 - 9999 should equal -9222. The BigInteger difference is: " << num3 - num2 << endl << endl;

    std::cout << "===== Testing Division =====" << endl;
    std::cout << "9999 / 777 should equal 12. The BigInteger quotient is: " << num2 / num3 << endl;
    std::cout << "9999 / -23454 should equal 0. The BigInteger quotient is: " << num2 / num1 << endl;
    std::cout << "-23454 / 9999 should equal -2. The BigInteger quotient is: " << num1 / num2 << endl;
    std::cout << "-23454 / -88888 should equal 0. The BigInteger quotient is: " << num1 / num4 << endl;
    std::cout << "-88888 / -23454 should equal 3. The BigInteger quotient is: " << num4 / num1 << endl << endl;

}