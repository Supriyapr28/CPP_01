# C++ Module 01 - Exercise 05 Notes (Harl 2.0)

## Objective

Create a `Harl` class with four **private** methods and one **public** method:

```cpp
class Harl
{
public:
	void complain(std::string level);

private:
	void debug(void);
	void info(void);
	void warning(void);
	void error(void);
};
```

`complain(level)` must call the right private method **without** a forest of if/else if/else.
The subject *forces* you to use **pointers to member functions**.

### Files required
- `Makefile`
- `main.cpp`
- `Harl.hpp` / `Harl.cpp`

---

## What is a pointer to member function?

A normal function pointer points at a free function. A **member** function pointer points at a
method of a class. It has an extra requirement: a member function always runs *on* an object,
so you need both the pointer **and** the object to call it.

### Declaring one

```cpp
void (Harl::*func)(void);
```

Read right-to-left with the `Harl::` as "of Harl":

- `func` — a pointer
- `Harl::*` — to a member function of `Harl`
- `(void)` — taking no arguments
- `void` — returning `void`

So: `func` is a pointer to a `Harl` member function taking nothing and returning nothing.

### Taking its address

```cpp
func = &Harl::debug;
```

Unlike a free function, you **must** write `&` here. `Harl::debug` alone is not enough.

### Calling it

```cpp
(this->*func)();
```

- `this` — the object the method runs on.
- `.*` / `->*` — the special "call member through pointer" operators.
- `(this->*func)()` — "call, on the object `*this`, the member function `func` points to".

---

## The `complain()` implementation

```cpp
void Harl::complain(std::string level)
{
	std::string levels[4] = {"DEBUG", "INFO", "WARNING", "ERROR"};
	void (Harl::*funcs[4])(void) = {&Harl::debug, &Harl::info, &Harl::warning, &Harl::error};

	for (int i = 0; i < 4; i++)
	{
		if (levels[i] == level)
		{
			(this->*funcs[i])();
			return;
		}
	}
}
```

What's happening:

1. `levels[]` and `funcs[]` are **parallel arrays**: index `i` in `levels` matches index `i`
   in `funcs` (`"DEBUG"` ↔ `debug`, `"INFO"` ↔ `info`, …).
2. Loop through the levels; when `levels[i] == level`, call `funcs[i]` on `*this`.
3. `return` stops after the first match. An unknown level simply matches nothing and the
   function returns silently.

The one `if` here is a *lookup*, not a "forest" of dispatch branches — the actual dispatch
happens through the pointer, which is exactly what the subject wants.

---

## Why not a forest of if/else?

```cpp
if (level == "DEBUG")      debug();
else if (level == "INFO")  info();
else if ...
```

That works but is rigid and repetitive. The pointer-to-member-function table maps each level
name to a function in a single data structure. It's a step toward data-driven dispatch and is
the required technique for the exercise.

---

## Build & run

```sh
cd ex05
make
./harl
```

Expected output:

```
[ DEBUG ]
I love having extra bacon for my 7XL-double-cheese-triple-pickle-special-ketchup burger. I really do!
[ INFO ]
I cannot believe adding extra bacon costs more money. You didn't put enough bacon in my burger! If you did, I wouldn't be asking for more!
[ WARNING ]
I think I deserve to have some extra bacon for free. I've been coming for years whereas you started working here since last month.
[ ERROR ]
This is unacceptable! I want to speak to the manager now.
```

(An unknown level like `"INVALID"` prints nothing.)

---

## Key takeaways

- `void (Harl::*p)(void)` declares a pointer to a `Harl` member function.
- Take its address with `&Harl::method`.
- Call it with `(obj.*p)()` or `(ptr->*p)()`.
- Parallel arrays of names and function pointers let you dispatch without if/else chains.
