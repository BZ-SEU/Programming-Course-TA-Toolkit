#import "/lib/template.typ": *
#import "/lib/msgbox.typ"
#import "/lib/problematic.typ": *

#show: project.with(title: "Proj01 Reference Answer")
#show: solution-style

= Problem 2

```cpp
#include <iostream>
using namespace std;
int main() {
    int a, b, t;
    cout << "Input a, b:";
    cin >> a >> b;
    t = a;
    a = b;
    b = t;  // Swap
    cout << "a:" << a << " b:" << b << endl;
    return 0;
}
```

The output depends on the compiler version. The following outputs are for reference only.

== Q1

```
<source>(5): error C2065: 'cout': undeclared identifier
<source>(6): error C2065: 'cin': undeclared identifier
<source>(10): error C2065: 'cout': undeclared identifier
<source>(10): error C2065: 'endl': undeclared identifier
Compiler returned: 2
```

The four symbols are declared in `iostream`. The compiler cannot see their declarations unless this header file is included.

== Q2

```
<source>(5): error C2065: 'cout': undeclared identifier
<source>(6): error C2065: 'cin': undeclared identifier
<source>(10): error C2065: 'cout': undeclared identifier
<source>(10): error C2065: 'endl': undeclared identifier
Compiler returned: 2
```

#set raw(lang: "cpp")

The four symbols are defined in the namespace `std`. If you remove the `using namespace std` statement, symbols in this namespaces are not exposed globally. Therefore, the compiler could not find the symbols you want in the global namespace.

To `using namespace std` globally is a bad practice. You can write it in function bodies or use `std::cin`, `std::cout` and `std::endl` instead.

#set raw(lang: none)

== Q3

```
<source>(2): error C3872: '0x203a': this character is not allowed in an identifier
<source>(3): error C2760: syntax error: 'int' was unexpected here; expected ';'
<source>(3): error C4430: missing type specifier - int assumed. Note: C++ does not support default-int
<source>(5): error C2065: 'cout': undeclared identifier
<source>(6): error C2065: 'cin': undeclared identifier
<source>(10): error C2065: 'cout': undeclared identifier
<source>(10): error C2065: 'endl': undeclared identifier
Compiler returned: 2
```

#set raw(lang: "cpp")

The character `；`(0x203a) is not a legal delimiter in C++ syntax. Instead, most modern compilers accept Unicode characters (including Chinese) as part of identifiers. Therefore, you are using the namespace `std；` instead of `std`. Moreover, the end-of-statement `;` is missing!

But why the type specifier of main is missing? The syntax of using statement can be expressed as ```"using" "namespace" identifier ';'```. During parsing, the token `int` before `main` is consumed in place of `;`, and hence it could not act as a type specifier.

#set raw(lang: none)

== Q4

```
<source>(7): error C2065: 't': undeclared identifier
<source>(9): error C2065: 't': undeclared identifier
Compiler returned: 2
```

The compiler can recognize `t` as a identifier at easy. However, since it is not declared, the compiler cannot find any information of this symbol in the current scope. Therefore, undeclared identifier error is emitted.

== Q5

```
Compiler returned: 0
```

#set raw(lang: "cpp")

Here no compiler errors is raised. But when we execute `b = a`, both `a` and `b` have the same value as `a` you input. After that, the value-copying statement `a = b` fails to work evidently.

#set raw(lang: none)

#msgbox.tip[
  1. When the compilation fails, you are advised to find the detailed information given by the compiler. This can help you grasp issues within your program.
  2. When you see similar error messages, you can refer to such cases. This can help you quickly locate the problem.
]

= Problem 3

== Sample code

#cody(read("src/0103.cpp"))

== Test cases

#test-cases(
  [`1`],
  [```
    Radius r: 1
    Ball surface area: 12.5664
    Ball volume: 4.18879
    Ball mass: 32.6726
    ```],
  [`2.5`],
  [```
    Radius r: 2.5
    Ball surface area: 78.5398
    Ball volume: 65.4498
    Ball mass: 510.509
    ```],
)

#set raw(lang: "cpp")

Try to declare constants with `const` (or `constexpr` after C++11) instead of using them directly in expressions. It would be crazy if you were to change the value of a constant used everywhere!

You are never encouraged to DEFINE constants, which is a common practice in C language. You should avoid `#define` unless you really want to generate complicated codes.

If you are familiar with modern C++ (specifically, C++20), you can use `std::numbers` as follows:

#set raw(lang: none)

```cpp
#include <numbers>
using std::numbers::pi;
// Then use `pi` as before
```

#set raw(lang: "cpp")

#msgbox.wrong-answer[
  1. The variables for area, volume and mass are all real numbers, so they are supposed to declared `float` or `double`.
  2. The `4/3` trap. Both $4$ and $3$ are integers, so the division result is integer $1$ as opposed to floating number $1.33...$. You should write `4.0/3`, `4.0f/3`, `4/3.0f`, or divide $3$ at last.
  3. You are expected to define $pi$ as a constant, instead of literal used in expressions, like `3.14 * r * r`. We are all familiar to $pi = 3.14$, but in programming we need a *precision* as high as possible. A common practice is to derive $pi$ from $arccos(-1)$.
  4. You should ensure your output clear enough. For example, spaces and prompts between statements are necessary.
]

#msgbox.tip[
  1. Try to give variables initial values where you declare them. For example, `int a = 5;` is better than `int a; a = 5;`. In this way, you are clearer about the usage of this variable.
  2. The symbol for density is $rho$, which is written `rho` in English and read as `/rəʊ/`. So do not use `rou` or `p` or `roh` to represent density. Most compilers support non-ascii letters, so you can just use `ρ` in your code (but not recommended). You can also add more information to this constant, as it is specific to this problem. The following naming are good practices: `BALL_DENSITY`, `ball_density`, `rho_ball`, `rho_iron`.
]

#set raw(lang: none)

= Problem 4

== Sample code

#cody(read("src/0104.cpp"))

= Problem 5 (Optional)

== Sample code

#cody(read("src/0105-1.cpp"))

It is better to use arrays and loops.

#cody(read("src/0105-2.cpp"), start: 3)

#cody(read("src/0105-3.cpp"), start: 3)

#msgbox.wrong-answer[
  1. Declare five numbers as integer, but forget to consider average as decimal and apply integer division.
  2. For user experience, you are expected to tell how many numbers should input.
]

#msgbox.tip[
  1. In this problem, you are encouraged to use _arrays_ and _loops_, which can make the program extensible.
  2. Input validation can guarantee a better score. For example, you can require each number $x$ satisfies $0 <=x <= 100$.
]
