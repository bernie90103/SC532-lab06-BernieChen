# Lab 06

This program reads `listings.csv`, stores each row in a `struct listing`,
sorts the complete structures by `host_name` and by `price`, and writes the
sorted data to new CSV files.

## Files

- `lab06.c`: C source code for the lab solution.
- `listings.csv`: Input file. It must be in the same directory as the program.
- `sorted_by_host_name.csv`: Output file sorted by `host_name`.
- `sorted_by_price.csv`: Output file sorted by `price`.

## Compile

```sh
gcc -Wall -Wextra -std=c11 lab06.c -o lab06
```

## Run

```sh
./lab06
```

The program displays the records that were read from `listings.csv`, then
creates `sorted_by_host_name.csv` and `sorted_by_price.csv`.
