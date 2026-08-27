# C++ Module 01 - Exercise 04 Notes (Sed is for losers)

## Objective

Write a program that takes **three arguments**:

```
./sed <filename> <s1> <s2>
```

It opens `filename`, copies its content into a new file `filename.replace`, and in the copy
replaces **every occurrence** of `s1` with `s2`.

### Rules
- C file functions (`fopen`, `fread`, `fwrite`, …) are **forbidden**.
- All `std::string` member functions are allowed **except** `std::string::replace`.
- Use `std::ifstream` and `std::ofstream` for file I/O.
- Handle errors (wrong arg count, missing file, empty `s1`, …).

### Files required
- `Makefile`
- `main.cpp`

---

## Why not `std::string::replace`?

`std::string::replace` would do the whole job in one call, but the subject forbids it to
make you implement the search-and-replace loop yourself with `find`, `erase`, and `insert`.

---

## The algorithm

```cpp
std::size_t pos = 0;
while ((pos = content.find(s1, pos)) != std::string::npos)
{
	content.erase(pos, s1.length());   // remove s1 at pos
	content.insert(pos, s2);           // put s2 in its place
	pos += s2.length();                // continue searching after s2
}
```

1. `find(s1, pos)` — find the next `s1` starting at `pos`. Returns `std::string::npos` when
   nothing is found.
2. `erase(pos, s1.length())` — delete `s1` from the string.
3. `insert(pos, s2)` — insert `s2` where `s1` was.
4. `pos += s2.length()` — skip past the newly inserted text so we don't re-match inside it
   (important when `s1` is a substring of `s2`, e.g. `s1 = "a"`, `s2 = "aa"`).

---

## Why read the whole file at once?

```cpp
std::stringstream buffer;
buffer << input.rdbuf();
std::string content = buffer.str();
```

`input.rdbuf()` gives the file's buffer; streaming it into a `stringstream` reads the entire
file into one string. This preserves **newlines exactly** — no risk of dropping a trailing
newline or adding an extra one, which is the classic bug with a line-by-line `getline` loop.

---

## Edge cases handled

- **Wrong argument count** → print usage, return 1.
- **Empty `s1`** → would cause `find("")` to return 0 forever (infinite loop), so we reject
  it up front.
- **`s1 == s2`** → erase then insert the same text; `pos` still advances, no infinite loop.
- **Missing input file** → error message, return 1.
- **`s1` longer than `s2`** → `erase` shrinks the string, `find` keeps working.

---

## Build & run

```sh
cd ex04
make
./sed test.txt hello bye
```

For an input `test.txt`:

```
hello world
hello again
```

the command above produces `test.txt.replace`:

```
bye world
bye again
```

---

## Key takeaways

- `std::ifstream` / `std::ofstream` are the C++ way to read/write files.
- Reading via `rdbuf()` into a `stringstream` is the clean way to get the whole file.
- A manual `find`/`erase`/`insert` loop reproduces what `std::string::replace` does.
- Always check file streams with `is_open()` and validate your inputs.
