# C++ Module 01 - Exercise 02 Notes (HI THIS IS BRAIN)

## Objective

Create a `std::string` holding `"HI THIS IS BRAIN"`, then access it three different ways:
- directly (the variable itself)
- through a **pointer** to it
- through a **reference** to it

For each, print the **memory address** and the **value**. The point is to see that all three
addresses are identical (they all refer to the *same* object) and all three values are the
same string.

---

## The code

```cpp
std::string str = "HI THIS IS BRAIN";   // the actual object
std::string* stringPTR = &str;          // a pointer that stores str's address
std::string& stringREF = str;           // a reference (alias) to str
```

---

## What is a pointer?

A pointer is a **variable that stores a memory address**. It does not hold the value itself;
it holds *where* the value lives.

```cpp
std::string* stringPTR = &str;
```

- `std::string*` — "pointer to a `std::string`".
- `&str` — "the address of `str`".
- So `stringPTR` holds the address of `str`.

To read the value through a pointer you **dereference** it with `*`:

```cpp
*stringPTR   // "the string at the address stored in stringPTR" → str's value
stringPTR    // the address itself
```

---

## What is a reference?

A reference is an **alias** — a second name for the *same* object. It is not a separate
variable that stores an address.

```cpp
std::string& stringREF = str;
```

- `std::string&` — "reference to a `std::string`".
- `stringREF` and `str` are now **the same thing**. There is only one `std::string` object,
  with two names.

Using a reference needs no `*`:

```cpp
stringREF     // just the value, exactly like writing str
&stringREF    // the address of the object (same as &str)
```

---

## Pointer vs reference — the key differences

| | Pointer | Reference |
|---|---|---|
| Syntax to declare | `T* p` | `T& r` |
| Must be initialized at declaration? | No (can be null / uninitialized) | **Yes** |
| Can be reassigned to another object? | Yes | No (stays bound forever) |
| Can be null? | Yes (`nullptr`) | No |
| Access value | `*p` (dereference) | `r` (directly) |

Rule of thumb: a reference is safer (always valid, always bound), a pointer is more flexible
(can point elsewhere, can be null).

---

## `&` and `*` — the two overloaded symbols

The same symbol means different things depending on context:

- `&` in a **declaration** → reference type: `std::string& ref = str;`
- `&` in an **expression** → address-of operator: `std::string* p = &str;`
- `*` in a **declaration** → pointer type: `std::string* p;`
- `*` in an **expression** → dereference operator: `*p` = the value at address `p`

Do not confuse them. In `std::string* stringPTR = &str;`:
- the `*` is part of the *type* ("pointer to string"),
- the `&` is the *address-of operator* ("give me the address of str").

---

## Why all three addresses are the same

Because there is only **one** string object:

- `&str` → its address.
- `stringPTR` → stores that same address.
- `&stringREF` → the address of the same object (a reference has no separate identity).

So the three "address" lines print the same number, and the three "value" lines print
`HI THIS IS BRAIN`.

---

## Line-by-line

```cpp
std::cout << "Memory address of the string variable: " << &str << std::endl;
// &str → the address of str

std::cout << "Memory address held by stringPTR: " << stringPTR << std::endl;
// stringPTR holds &str, so this prints the same address (no * needed)

std::cout << "Memory address held by stringREF: " << &stringREF << std::endl;
// &stringREF → same address again, because stringREF IS str

std::cout << "Value of the string variable: " << str << std::endl;
// the value directly

std::cout << "Value pointed to by stringPTR: " << *stringPTR << std::endl;
// *stringPTR → the value at the stored address

std::cout << "Value pointed to by stringREF: " << stringREF << std::endl;
// stringREF → the value directly (no * needed)
```

---

## Key takeaways

- A **pointer** stores an address and needs `*` to reach the value.
- A **reference** is an alias and needs no `*`.
- `&` means "address of" in expressions, but "reference" in declarations.
- Both a pointer and a reference can refer to the same single object — that's why the
  addresses match.
