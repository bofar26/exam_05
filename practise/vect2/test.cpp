
#include "vect2.hpp"
#include <iostream>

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

bool same(const vect2& v, int x, int y)
{
    return v[0] == x && v[1] == y;
}

int main()
{
    std::cout << "\n===== CONSTRUCTORS =====\n";

    vect2 a;
    check("default constructor", same(a, 0, 0));

    vect2 b(1, 2);
    check("parameter constructor", same(b, 1, 2));

    vect2 c(b);
    check("copy constructor", same(c, 1, 2));

    vect2 d;
    d = b;
    check("copy assignment", same(d, 1, 2));

    b[0] = 99;
    check("copy is independent", same(c, 1, 2));

    std::cout << "\n===== ADDITION =====\n";

    check("addition", same(vect2(1, 2) + vect2(3, 4), 4, 6));
    check("addition negative", same(vect2(-5, 3) + vect2(2, -7), -3, -4));
    check("addition zero", same(vect2(4, 5) + vect2(0, 0), 4, 5));

    vect2 add(1, 2);
    add += vect2(3, 4);
    check("operator +=", same(add, 4, 6));

    add += add;
    check("self +=", same(add, 8, 12));

    std::cout << "\n===== SUBTRACTION =====\n";

    check("subtraction", same(vect2(5, 8) - vect2(2, 3), 3, 5));
    check("subtraction negative", same(vect2(1, 2) - vect2(5, 7), -4, -5));

    vect2 sub(5, 8);
    sub -= vect2(2, 3);
    check("operator -=", same(sub, 3, 5));

    sub -= sub;
    check("self -=", same(sub, 0, 0));

    std::cout << "\n===== UNARY OPERATORS =====\n";

    check("unary minus", same(-vect2(3, -4), -3, 4));
    check("double minus", same(-(-vect2(3, 4)), 3, 4));

    std::cout << "\n===== MULTIPLICATION =====\n";

    check("vector * scalar", same(vect2(2, 3) * 4, 8, 12));
    check("scalar * vector", same(4 * vect2(2, 3), 8, 12));
    check("multiply by zero", same(vect2(2, 3) * 0, 0, 0));
    check("multiply negative", same(vect2(2, -3) * -2, -4, 6));

    vect2 mul(2, 3);
    mul *= 5;
    check("operator *=", same(mul, 10, 15));

    std::cout << "\n===== PREFIX ++ =====\n";

    vect2 pre(1, 2);
    vect2& pre_ref = ++pre;

    check("prefix modifies object", same(pre, 2, 3));
    check("prefix returns new value", same(pre_ref, 2, 3));
    check("prefix returns reference", &pre_ref == &pre);

    ++(++pre);
    check("chained prefix ++", same(pre, 4, 5));

    std::cout << "\n===== POSTFIX ++ =====\n";

    vect2 post(1, 2);
    vect2 old_post = post++;

    check("postfix returns old value", same(old_post, 1, 2));
    check("postfix modifies object", same(post, 2, 3));

    vect2 post_copy = post++;
    check("second postfix old value", same(post_copy, 2, 3));
    check("second postfix new object", same(post, 3, 4));

    std::cout << "\n===== PREFIX -- =====\n";

    vect2 dec(5, 6);
    vect2& dec_ref = --dec;

    check("prefix -- modifies object", same(dec, 4, 5));
    check("prefix -- returns new value", same(dec_ref, 4, 5));
    check("prefix -- returns reference", &dec_ref == &dec);

    --(--dec);
    check("chained prefix --", same(dec, 2, 3));

    std::cout << "\n===== POSTFIX -- =====\n";

    vect2 post_dec(5, 6);
    vect2 old_dec = post_dec--;

    check("postfix -- returns old value", same(old_dec, 5, 6));
    check("postfix -- modifies object", same(post_dec, 4, 5));

    std::cout << "\n===== INDEX ACCESS =====\n";

    vect2 index(10, 20);

    check("index 0", index[0] == 10);
    check("index 1", index[1] == 20);

    index[0] = -5;
    index[1] = 42;

    check("index modification", same(index, -5, 42));

    const vect2 const_index(7, 9);
    check("const index 0", const_index[0] == 7);
    check("const index 1", const_index[1] == 9);

    std::cout << "\n===== COMPARISONS =====\n";

    check("equal true", vect2(1, 2) == vect2(1, 2));
    check("equal false", !(vect2(1, 2) == vect2(1, 3)));
    check("not equal true", vect2(1, 2) != vect2(2, 2));
    check("not equal false", !(vect2(1, 2) != vect2(1, 2)));
    check("negative equality", vect2(-1, -2) == vect2(-1, -2));

    std::cout << "\n===== COMPLEX EXPRESSIONS =====\n";

    check("addition chain",
          same(vect2(1, 2) + vect2(3, 4) + vect2(5, 6), 9, 12));

    check("multiply then add",
          same(vect2(1, 2) * 3 + vect2(4, 5), 7, 11));

    check("subtract then multiply",
          same((vect2(5, 7) - vect2(2, 3)) * 2, 6, 8));

    vect2 chain(1, 2);
    chain += vect2(2, 3);
    chain *= 2;
    chain -= vect2(1, 1);

    check("compound operations", same(chain, 5, 9));

    std::cout << "\n===== CONST OBJECT =====\n";

    const vect2 cv(3, 4);

    check("const addition", same(cv + vect2(1, 2), 4, 6));
    check("const subtraction", same(cv - vect2(1, 1), 2, 3));
    check("const multiplication", same(cv * 2, 6, 8));
    check("const unary minus", same(-cv, -3, -4));
    check("const object unchanged", same(cv, 3, 4));

    std::cout << "\n===== OUTPUT =====\n";

    std::cout << "Expected: {3, 4}" << std::endl;
    std::cout << "Actual:   " << vect2(3, 4) << std::endl;

    std::cout << "Expected: {-3, -4}" << std::endl;
    std::cout << "Actual:   " << vect2(-3, -4) << std::endl;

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
