#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <stdexcept>
#include <cstdint>
using namespace std;

class BigInt
{
    string number;   // Stores the number as a string
    bool isNegative; // True if number is negative

    // Remove unnecessary leading zeros from the number string
    void removeLeadingZeros()
    {
        size_t i = 0;
        while (i < number.length() && number[i] == '0')
        {
            i++;
        }
        number.erase(0, i);
        if (number.empty())
        {
            number = "0";
        }
        if (number == "0")
        {
            isNegative = false;
        }
    }

    // Compare absolute values of two BigInts (ignore signs)
    // Returns: 1 if |this| > |other|, 0 if equal, -1 if |this| < |other|
    int compareMagnitude(const BigInt &other) const
    {
        if (number.length() > other.number.length())
        {
            return 1;
        }
        if (number.length() < other.number.length())
        {
            return -1;
        }
        for (size_t i = 0; i < number.length(); i++)
        {
            if (number[i] > other.number[i])
            {
                return 1;
            }
            if (number[i] < other.number[i])
            {
                return -1;
            }
        }
        return 0;
    }

    static string addDigits(const string &a, const string &b)
    {
        string result;
        int carry = 0;
        int i = (int)a.size() - 1;
        int j = (int)b.size() - 1;
        while (i >= 0 || j >= 0 || carry)
        {
            int sum = carry;
            if (i >= 0)
                sum += a[i--] - '0';
            if (j >= 0)
                sum += b[j--] - '0';
            result += char('0' + sum % 10);
            carry = sum / 10;
        }
        reverse(result.begin(), result.end());
        return result;
    }

    static string subDigits(const string &a, const string &b)
    {
        string result;
        int borrow = 0;
        int i = (int)a.size() - 1;
        int j = (int)b.size() - 1;
        while (i >= 0)
        {
            int diff = (a[i--] - '0') - borrow;
            if (j >= 0)
                diff -= b[j--] - '0';
            if (diff < 0)
            {
                diff += 10;
                borrow = 1;
            }
            else
                borrow = 0;
            result += char('0' + diff);
        }
        reverse(result.begin(), result.end());
        return result;
    }

public:
    // Default constructor - initialize to zero
    BigInt()
    {
        number = "0";
        isNegative = false;
    }

    // Constructor from 64-bit integer
    BigInt(int64_t value)
    {
        if (value < 0)
        {
            isNegative = true;
            // Convert negative value to string and remove '-'
            number = to_string(value);
            number = number.substr(1);
        }
        else
        {
            isNegative = false;
            number = to_string(value);
        }
        removeLeadingZeros();
    }

    // Constructor from string representation
    BigInt(const string &str)
    {
        if (!str.empty() && str[0] == '-')
        {
            isNegative = true;
            number = str.substr(1);
        }
        else
        {
            isNegative = false;
            number = str;
        }

        removeLeadingZeros();
    }

    // Copy constructor
    BigInt(const BigInt &other)
    {
        number = other.number;
        isNegative = other.isNegative;
    }

    // Destructor
    ~BigInt() {}

    // Assignment operator
    BigInt &operator=(const BigInt &other)
    {
        if (this == &other){
        return *this;
    number = other.number;
    isNegative = other.isNegative;

    return *this;
}
     ostream& operator<<(ostream& os, const BigInt& num){
     os << num.toString();
    return os;
     }
     istream& operator>>(istream& is, BigInt& num)
      {
       string str;
         is >> str;

          if (is)
        {
        BigInt temp(str);
        num = temp;
      }

    return is;
  }
}

    // Unary negation operator (-x)
    BigInt operator-() const {
		BigInt result(*this);
		if (result.number != "0") { 
			result.isNegative = !result.isNegative;
		}
        
    BigInt operator-() const
    {
        BigInt result;
        // TODO: Implement negation logic
        return result;
    }

    // Unary plus operator (+x)
    BigInt operator+() const {
        BigInt result(*this);
    BigInt operator+() const
    {
        BigInt result;
        // TODO: Implement this operator
        return result;
    }

    // Addition assignment operator (x += y)
    BigInt &operator+=(const BigInt &other)
    {
        if (isNegative == other.isNegative)
        {
            // same sign: add, keep the sign
            number = addDigits(number, other.number);
        }
        else if (compareMagnitude(other) >= 0)
        {
            // different sign, we are bigger: subtract, keep our sign
            number = subDigits(number, other.number);
        }
        else
        {
            // different sign, other is bigger: subtract, take other's sign
            number = subDigits(other.number, number);
            isNegative = other.isNegative;
        }
        removeLeadingZeros();
        return *this;
    }

    // Subtraction assignment operator (x -= y)
    BigInt &operator-=(const BigInt &other)
    {
        BigInt negated = -other;
        return *this += negated;
    }

    // Multiplication assignment operator (x *= y)
    BigInt &operator*=(const BigInt &other)
    {
        bool negative = (isNegative != other.isNegative);
        int n1 = (int)number.size();
        int n2 = (int)other.number.size();

        vector<int> res(n1 + n2, 0);
        for (int i = n1 - 1; i >= 0; i--)
            for (int j = n2 - 1; j >= 0; j--)
                res[i + j + 1] += (number[i] - '0') * (other.number[j] - '0');

        for (int k = n1 + n2 - 1; k > 0; k--)
        {
            res[k - 1] += res[k] / 10;
            res[k] %= 10;
        }

        string s;
        for (int d : res)
            s += char('0' + d);
        number = s;
        isNegative = negative;
        removeLeadingZeros();
        return *this;
    }

    // Division assignment operator (x /= y)
    BigInt &operator/=(const BigInt &other)
    {
        if (other.number == "0")
            throw runtime_error("Division by zero");

        bool negative = (isNegative != other.isNegative);
        string digits = number;
        BigInt divisor(other);
        divisor.isNegative = false;

        BigInt remainder;
        string quotient;
        for (char c : digits)
        {
            remainder.number += c;
            remainder.removeLeadingZeros();
            int count = 0;
            while (remainder.compareMagnitude(divisor) >= 0)
            {
                remainder -= divisor;
                count++;
            }
            quotient += char('0' + count);
        }

        number = quotient;
        isNegative = negative;
        removeLeadingZeros();
        return *this;
    }

    // Modulus assignment operator (x %= y)
    BigInt &operator%=(const BigInt &other)
    {
        if (other.number == "0")
            throw runtime_error("Division by zero");
        BigInt q(*this);
        q /= other;
        q *= other;
        return *this -= q;
    }

    // Pre-increment operator (++x)
    BigInt& operator++() {
		*this += BigInt(1);
    BigInt &operator++()
    {
        // TODO: Implement this operator
        return *this;
    }

    // Post-increment operator (x++)
    BigInt operator++(int) {
        BigInt temp(*this);
		++(*this);
        
    BigInt operator++(int)
    {
        BigInt temp;
        // TODO: Implement this operator
        return temp;
    }

    // Pre-decrement operator (--x)
    BigInt& operator--() {
		*this -= BigInt(1);
    BigInt &operator--()
    {
        // TODO: Implement this operator
        return *this;
    }

    // Post-decrement operator (x--)
    BigInt operator--(int) {
        BigInt temp(*this);
		--(*this);
        
    BigInt operator--(int)
    {
        BigInt temp;
        // TODO: Implement this operator
        return temp;
    }

    // Convert BigInt to string representation
    string toString() const
    {
        // TODO: Implement this function
        return "";
    }

    // Output stream operator (for printing)
    friend ostream &operator<<(ostream &os, const BigInt &num)
    {
        // TODO: Implement this operator
        return os;
    }

    // Input stream operator (for reading from input)
    friend istream &operator>>(istream &is, BigInt &num)
    {
        // TODO: Implement this operator
        return is;
    }

    // Friend declarations for comparison operators
    friend bool operator==(const BigInt &lhs, const BigInt &rhs);
    friend bool operator<(const BigInt &lhs, const BigInt &rhs);
};

BigInt operator+(BigInt lhs, const BigInt &rhs)
{
    lhs += rhs;
    return lhs;
}
BigInt operator-(BigInt lhs, const BigInt &rhs)
{
    lhs -= rhs;
    return lhs;
}
BigInt operator*(BigInt lhs, const BigInt &rhs)
{
    lhs *= rhs;
    return lhs;
}
BigInt operator/(BigInt lhs, const BigInt &rhs)
{
    lhs /= rhs;
    return lhs;
}
BigInt operator%(BigInt lhs, const BigInt &rhs)
{
    lhs %= rhs;
    return lhs;
}
// Equality comparison operator (x == y)
bool operator==(const BigInt &lhs, const BigInt &rhs)
{
    if (lhs.isNegative != rhs.isNegative)
    {
        return false;
    }
    return lhs.number == rhs.number;
}

// Inequality comparison operator (x != y)
bool operator!=(const BigInt &lhs, const BigInt &rhs)
{
    return !(lhs == rhs);
}

// Less-than comparison operator (x < y)
bool operator<(const BigInt &lhs, const BigInt &rhs)
{
    if (lhs.isNegative != rhs.isNegative)
    {
        return lhs.isNegative;
    }
    int cmp = lhs.compareMagnitude(rhs);
    if (lhs.isNegative)
    {
        return cmp == 1;
    }
    return cmp == -1;
}

// Less-than-or-equal comparison operator (x <= y)
bool operator<=(const BigInt &lhs, const BigInt &rhs)
{
    return (lhs < rhs) || (lhs == rhs);
}

// Greater-than comparison operator (x > y)
bool operator>(const BigInt &lhs, const BigInt &rhs)
{
    return !(lhs <= rhs);
}

// Greater-than-or-equal comparison operator (x >= y)
bool operator>=(const BigInt &lhs, const BigInt &rhs)
{
    return !(lhs < rhs);
}

int main()
{
    cout << "=== BigInt Class Test Program ===" << endl
         << endl;
    cout << "NOTE: All functions are currently empty." << endl;
    cout << "Your task is to implement ALL the functions above." << endl;
    cout << "The tests below will work once you implement them correctly." << endl
         << endl;

    /*
    // Test 1: Constructors and basic output
    cout << "1. Constructors and output:" << endl;
    BigInt a(12345);              // Should create BigInt from integer
    BigInt b("-67890");           // Should create BigInt from string
    BigInt c("0");                // Should handle zero correctly
    BigInt d = a;                 // Should use copy constructor
    cout << "a (from int): " << a << endl;        // Should print "12345"
    cout << "b (from string): " << b << endl;     // Should print "-67890"
    cout << "c (zero): " << c << endl;            // Should print "0"
    cout << "d (copy of a): " << d << endl << endl; // Should print "12345"

    // Test 2: Arithmetic operations
    cout << "2. Arithmetic operations:" << endl;
    cout << "a + b = " << a + b << endl;          // Should calculate 12345 + (-67890)
    cout << "a - b = " << a - b << endl;          // Should calculate 12345 - (-67890)
    cout << "a * b = " << a * b << endl;          // Should calculate 12345 * (-67890)
    cout << "b / a = " << b / a << endl;          // Should calculate (-67890) / 12345
    cout << "a % 100 = " << a % BigInt(100) << endl << endl; // Should calculate 12345 % 100

    // Test 3: Relational operators
    cout << "3. Relational operators:" << endl;
    cout << "a == d: " << (a == d) << endl;       // Should be true (12345 == 12345)
    cout << "a != b: " << (a != b) << endl;       // Should be true (12345 != -67890)
    cout << "a < b: " << (a < b) << endl;         // Should be false (12345 < -67890)
    cout << "a > b: " << (a > b) << endl;         // Should be true (12345 > -67890)
    cout << "c == 0: " << (c == BigInt(0)) << endl << endl; // Should be true (0 == 0)

    // Test 4: Unary operators and increments
    cout << "4. Unary operators and increments:" << endl;
    cout << "-a: " << -a << endl;                 // Should print "-12345"
    cout << "++a: " << ++a << endl;               // Should increment and print "12346"
    cout << "a--: " << a-- << endl;               // Should print "12346" then decrement
    cout << "a after decrement: " << a << endl << endl; // Should print "12345"

    // Test 5: Large number operations
    cout << "5. Large number operations:" << endl;
    BigInt num1("12345678901234567890");
    BigInt num2("98765432109876543210");
    cout << "Very large addition: " << num1 + num2 << endl;
    cout << "Very large multiplication: " << num1 * num2 << endl << endl;

    // Test 6: Edge cases and error handling
    cout << "6. Edge cases:" << endl;
    BigInt zero(0);
    BigInt one(1);
    try {
        BigInt result = one / zero;               // Should throw division by zero error
        cout << "Division by zero succeeded (unexpected)" << endl;
    } catch (const runtime_error& e) {
        cout << "Division by zero correctly threw error: " << e.what() << endl;
    }
    cout << "Multiplication by zero: " << one * zero << endl;        // Should be "0"
    cout << "Negative multiplication: " << BigInt(-5) * BigInt(3) << endl;  // Should be "-15"
    cout << "Negative division: " << BigInt(-10) / BigInt(3) << endl;       // Should be "-3"
    cout << "Negative modulus: " << BigInt(-10) % BigInt(3) << endl;        // Should be "-1"
    */

    return 0;
}
 
