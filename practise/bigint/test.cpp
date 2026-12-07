
#include "bigint.hpp"
#include <iostream>
#include <sstream>
#include <string>
#include <cstddef>

static int tests = 0;
static int failed = 0;

void check(const char* name, bool condition)
{
    ++tests;
    std::cout << (condition ? "[PASS] " : "[FAIL] ")
              << name << std::endl;
    if (!condition)
        ++failed;
}

std::string to_string_bigint(const bigint& value)
{
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

bool same(const bigint& value, const std::string& expected)
{
    return to_string_bigint(value) == expected;
}

int main()
{
    std::cout << "\n===== CONSTRUCTORS =====\n";

    bigint a;
    check("default constructor", same(a, "0"));

    bigint b(42);
    check("integer constructor", same(b, "42"));

    check("construct zero", same(bigint(0), "0"));
    check("construct one", same(bigint(1), "1"));
    check("construct 1000", same(bigint(1000), "1000"));

    bigint c(b);
    check("copy constructor", same(c, "42"));

    bigint d;
    d = b;
    check("copy assignment", same(d, "42"));

    b = bigint(99);
    check("copy is independent", same(c, "42"));

    d = d;
    check("self assignment", same(d, "42"));

    std::cout << "\n===== ADDITION =====\n";

    check("42 + 21",
          same(bigint(42) + bigint(21), "63"));

    check("0 + 0",
          same(bigint(0) + bigint(0), "0"));

    check("0 + 42",
          same(bigint(0) + bigint(42), "42"));

    check("42 + 0",
          same(bigint(42) + bigint(0), "42"));

    check("99 + 1 carry",
          same(bigint(99) + bigint(1), "100"));

    check("999 + 1 carry",
          same(bigint(999) + bigint(1), "1000"));

    check("9999 + 9999",
          same(bigint(9999) + bigint(9999), "19998"));

    check("different lengths",
          same(bigint(12345) + bigint(6), "12351"));

    check("addition does not modify operands",
          same(bigint(42) + bigint(21), "63"));

    std::cout << "\n===== ADDITION ASSIGNMENT =====\n";

    bigint add(42);
    add += bigint(21);
    check("operator +=", same(add, "63"));

    add += bigint(0);
    check("+= zero", same(add, "63"));

    add += add;
    check("self +=", same(add, "126"));

    bigint zero;
    zero += bigint(42);
    check("zero += 42", same(zero, "42"));

    std::cout << "\n===== PREFIX ++ =====\n";

    bigint pre(99);
    bigint& pre_ref = ++pre;

    check("prefix ++ modifies object", same(pre, "100"));
    check("prefix ++ returns new value", same(pre_ref, "100"));
    check("prefix ++ returns reference", &pre_ref == &pre);

    ++(++pre);
    check("chained prefix ++", same(pre, "102"));

    std::cout << "\n===== POSTFIX ++ =====\n";

    bigint post(99);
    bigint old_post = post++;

    check("postfix returns old value", same(old_post, "99"));
    check("postfix modifies object", same(post, "100"));

    bigint old_post2 = post++;
    check("second postfix old value", same(old_post2, "100"));
    check("second postfix new object", same(post, "101"));

    std::cout << "\n===== LEFT SHIFT =====\n";

    check("42 << 0",
          same(bigint(42) << bigint(0), "42"));

    check("42 << 1",
          same(bigint(42) << bigint(1), "420"));

    check("42 << 3",
          same(bigint(42) << bigint(3), "42000"));

    check("0 << 100",
          same(bigint(0) << bigint(100), "0"));

    check("1 << 10",
          same(bigint(1) << bigint(10), "10000000000"));

    check("123 << 5",
          same(bigint(123) << bigint(5), "12300000"));

    bigint left(1337);
    left <<= bigint(4);
    check("operator <<=", same(left, "13370000"));

    left <<= bigint(0);
    check("<<= zero", same(left, "13370000"));

    bigint left_original(42);
    bigint left_result = left_original << bigint(3);

    check("left shift result", same(left_result, "42000"));
    check("left shift does not modify original",
          same(left_original, "42"));

    std::cout << "\n===== RIGHT SHIFT =====\n";

    check("12345 >> 0",
          same(bigint(12345) >> bigint(0), "12345"));

    check("12345 >> 1",
          same(bigint(12345) >> bigint(1), "1234"));

    check("12345 >> 2",
          same(bigint(12345) >> bigint(2), "123"));

    check("12345 >> 4",
          same(bigint(12345) >> bigint(4), "1"));

    check("12345 >> 5",
          same(bigint(12345) >> bigint(5), "0"));

    check("12345 >> 6",
          same(bigint(12345) >> bigint(6), "0"));

    check("12345 >> 100",
          same(bigint(12345) >> bigint(100), "0"));

    check("0 >> 100",
          same(bigint(0) >> bigint(100), "0"));

    bigint right(13370000);
    right >>= bigint(2);
    check("operator >>=", same(right, "133700"));

    right >>= bigint(6);
    check("right shift to zero", same(right, "0"));

    bigint right_original(12345);
    bigint right_result = right_original >> bigint(2);

    check("right shift result", same(right_result, "123"));
    check("right shift does not modify original",
          same(right_original, "12345"));

    std::cout << "\n===== COMPARISONS =====\n";

    bigint small(42);
    bigint large(1337);
    bigint equal(42);

    check("42 < 1337", small < large);
    check("1337 < 42 false", !(large < small));
    check("42 < 42 false", !(small < equal));

    check("1337 > 42", large > small);
    check("42 > 1337 false", !(small > large));
    check("42 > 42 false", !(small > equal));

    check("42 <= 1337", small <= large);
    check("42 <= 42", small <= equal);
    check("1337 <= 42 false", !(large <= small));

    check("1337 >= 42", large >= small);
    check("42 >= 42", small >= equal);
    check("42 >= 1337 false", !(small >= large));

    check("42 == 42", small == equal);
    check("42 == 1337 false", !(small == large));

    check("42 != 1337", small != large);
    check("42 != 42 false", !(small != equal));

    check("100 > 99", bigint(100) > bigint(99));
    check("99 < 100", bigint(99) < bigint(100));
    check("1000 > 999", bigint(1000) > bigint(999));

    std::cout << "\n===== COMPLEX EXPRESSIONS =====\n";

    check("(23 << 10) + 42",
          same((bigint(23) << bigint(10)) + bigint(42),
               "230000000042"));

    check("(99 + 1) << 2",
          same((bigint(99) + bigint(1)) << bigint(2),
               "10000"));

    check("(12345 >> 2) + 7",
          same((bigint(12345) >> bigint(2)) + bigint(7),
               "130"));

    check("shift left then right",
          same((bigint(123) << bigint(5)) >> bigint(5),
               "123"));

    check("addition chain",
          same(bigint(1) + bigint(2) + bigint(3), "6"));

    std::cout << "\n===== CONST OBJECT =====\n";

    const bigint cv(123);

    check("const addition",
          same(cv + bigint(7), "130"));

    check("const left shift",
          same(cv << bigint(2), "12300"));

    check("const right shift",
          same(cv >> bigint(2), "1"));

    check("const comparison", cv > bigint(100));
    check("const object unchanged", same(cv, "123"));

    std::cout << "\n===== LARGE NUMBERS =====\n";

    bigint huge(1);
    huge <<= bigint(100);

    check("1 shifted 100 digits",
          same(huge, "1" + std::string(100, '0')));

    check("huge + 1",
          same(huge + bigint(1),
               "1" + std::string(99, '0') + "1"));

    check("huge >> 100",
          same(huge >> bigint(100), "1"));

    check("huge >> 101",
          same(huge >> bigint(101), "0"));

    bigint huge_shift(1);
    huge_shift <<= bigint(100);
    check("large shift count",
          same(bigint(123) >> huge_shift, "0"));

    std::cout << "\n===== FINAL RESULT =====\n";

    std::cout << "Tests:  " << tests << std::endl;
    std::cout << "Passed: " << tests - failed << std::endl;
    std::cout << "Failed: " << failed << std::endl;

    if (failed == 0)
        std::cout << "ALL TESTS PASSED!" << std::endl;
    else
        std::cout << "SOME TESTS FAILED!" << std::endl;

    return failed == 0 ? 0 : 1;
}
