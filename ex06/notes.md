# C++ Module 01 - Exercise 06 Notes (Harl filter)

## Objective

Filter Harl's complaints by level. The program takes **one argument** — a level — and
prints all messages **from that level and above**:

```
$> ./harlFilter WARNING
[ WARNING ]
I think I deserve to have some extra bacon for free. I've been coming for years whereas you started working here since last month.
[ ERROR ]
This is unacceptable! I want to speak to the manager now.

$> ./harlFilter "I am not sure how tired I am today..."
[ Probably complaining about insignificant problems ]
```

The level order is `DEBUG < INFO < WARNING < ERROR`. The subject requires you to use a
**switch statement** (and name the executable `harlFilter`).

### Files required
- `Makefile`
- `main.cpp`
- `Harl.hpp` / `Harl.cpp` (same `Harl` as ex05)

---

## The `switch` statement

A `switch` jumps to a matching `case` label based on an integer (or enum) value:

```cpp
switch (getLevel(argv[1]))
{
	case 1: harl.complain("DEBUG");   /* fall through */
	case 2: harl.complain("INFO");    /* fall through */
	case 3: harl.complain("WARNING"); /* fall through */
	case 4: harl.complain("ERROR");   break;
	default:
		std::cout << "[ Probably complaining about insignificant problems ]" << std::endl;
}
```

---

## Why the fall-through?

Normally you put a `break` after every case to stop execution. Here we **deliberately omit**
the `break` for cases 1–3 so execution keeps going into the next case.

That's exactly what "this level and above" means:

- `getLevel` returns `1` for `DEBUG` → falls through all of 1, 2, 3, 4 → prints **all four**.
- `2` for `INFO` → falls through 2, 3, 4 → prints `INFO`, `WARNING`, `ERROR`.
- `3` for `WARNING` → falls through 3, 4 → prints `WARNING`, `ERROR`.
- `4` for `ERROR` → only `ERROR`.
- `0` for anything else → `default` → "insignificant problems".

The `break` on `case 4` stops the run so we don't also hit `default`.

---

## Mapping a level string to a number

`switch` can't compare strings directly, so `getLevel()` converts the level name to an int:

```cpp
static int getLevel(const std::string& level)
{
	std::string levels[4] = {"DEBUG", "INFO", "WARNING", "ERROR"};

	for (int i = 0; i < 4; i++)
		if (levels[i] == level)
			return i + 1;
	return 0;
}
```

`1..4` for the four levels, `0` for unknown input (which routes to `default`).

---

## Reusing `Harl`

The `Harl` class is unchanged from ex05 — `complain()` already knows how to print one level
via pointers to member functions. ex06 just decides *which* levels to print by calling
`complain()` from each falling-through case.

---

## Build & run

```sh
cd ex06
make
./harlFilter DEBUG
./harlFilter WARNING
./harlFilter ERROR
./harlFilter "random noise"
```

Sample output for `./harlFilter INFO`:

```
[ INFO ]
I cannot believe adding extra bacon costs more money. You didn't put enough bacon in my burger! If you did, I wouldn't be asking for more!
[ WARNING ]
I think I deserve to have some extra bacon for free. I've been coming for years whereas you started working here since last month.
[ ERROR ]
This is unacceptable! I want to speak to the manager now.
```

---

## Key takeaways

- `switch` dispatches on an integer value, not a string.
- Omitting `break` (fall-through) runs multiple cases in order — perfect for "level and
  above" filtering.
- A `default` case catches anything unmatched (the "insignificant problems" message).
- `getLevel()` bridges the gap between the string argument and the integer the `switch` needs.
