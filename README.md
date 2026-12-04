=+=+= CALCULUS II HONORS PROJECT: NUMERICAL INTEGRATION SIMULATOR =+=+=

=- FILE INFO -=

- | `include/Expression.h` & `src/Expression.cpp` | - read & evaulate inputted math expressions
- | `include/Integration.h` & `src/Integration.cpp` | - compute the different numerical integration methods
- | `include/Examples.h` & `src/Examples.cpp` | - define the built-in example integrals (w/ exact values)
- | `include/Results.h`, `src/Results.cpp` | - print tables, report errors, & export CSV files
- | `include/App.h`, `src/App.cpp` | - handle menu, prompts, invalid input, & user choices
- | `include/Tests.h`, `src/Tests.cpp` | - check expressions, formulas, & handle errors
- | `src/main.cpp` | - launch menu / tests

=- HOW TO USE -=

1) run program and select **1** to try a built-in example, **3** for help/info, or **2** to input your own custom function
2) when inputting a custom function, enter your own lower/upper bounds (constants like `pi` or `pi/2` are ok)
3) OPTIONAL: input the *exact known value* of the integral to compare & find **absolute error** (e.g. `1/3` for `x^2` on `[0,1]`)
4) enter an (even) subdivision count, or press enter for the default of **8**. the program will use `n`, `2n`, `4n`, and `8n`.
5) review the tables. when prompted, enter Y to save your table as a CSV file or N for no.
6) return to the menu, exit, or try another integral!

=- THE MATH -=

each integration is divided into `n` subintervals of `h=(b-a)/n` width. 
in each grid, the program computes every single method with *one* pass.
sums are stored in `long doubles` to limit rounding.
it then evaluates the typed formula **2n+1** times.
it does NOT rerun the expression parser for all points.

=- ADDITIONAL INFO -=

- angle inputs for trig functions are in **radians**!
- function names are case-insensitive
- use parentheses in functions (`sin(x)` not `sin x`)
- implicit multiplication works (`2x`, `3(x+1)`, `sin(x)cos(x)`)
- absolute error is only generated for custom functions if the exact value is manually inputted
- numerical methods cannot detect all discontinuities between points

thank you for reading!
ฅ^•ﻌ•^ฅ
