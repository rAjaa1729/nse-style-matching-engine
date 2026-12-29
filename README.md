# NSE-style matching engine

A C++ program that matches buy and sell orders for one stock, following NSE's rules for normal trading.
Work in progress.

## Test

The test sends 100,000 random orders to the engine and to a second, much simpler one, and checks that every trade matches.

```bash
clang++ -std=c++17 -O2 tests/random_test.cpp src/order_book.cpp -o engine_test && ./engine_test
```
