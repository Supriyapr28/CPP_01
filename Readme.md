# C++ Module 01

Memory allocation, pointers to members, references, and switch statements.

| Exercise | Name | Binary |
|----------|------|--------|
| ex00 | BraiiiiiiinnnzzzZ | `zombie` |
| ex01 | Moar brainz! | `zombie` |
| ex02 | HI THIS IS BRAIN | `brain` |
| ex03 | Unnecessary violence | `violence` |
| ex04 | Sed is for losers | `sed` |
| ex05 | Harl 2.0 | `harl` |
| ex06 | Harl filter | `harlFilter` |

---

## ex00 — BraiiiiiiinnnzzzZ

### Objective
Implement a `Zombie` class with a private `name` and an `announce()` method. Allocate a
`Zombie` on the **heap** with `newZombie()` (returns a pointer) and on the **stack** with
`randomChump()` (announces immediately). Understand the difference between the two and who
is responsible for deletion.

### Files required
- `Makefile`
- `main.cpp`
- `Zombie.hpp`
- `Zombie.cpp`
- `newZombie.cpp`
- `randomChump.cpp`

### Build & run
```sh
cd ex00
make
./zombie
```

### Expected output
```
Bob: BraiiiiiiinnnzzzZ...
Bob is destroyed
Alice: BraiiiiiiinnnzzzZ...
Alice is destroyed
```

---

## ex01 — Moar brainz!

### Objective
Implement `Zombie* zombieHorde(int N, std::string name)` which allocates `N` zombies in a
**single** allocation, initializes them with the given name, and returns a pointer to the
first zombie. Test by announcing each one, then free the whole horde with `delete[]`.
Understand array allocation vs. single allocation.

### Files required
- `Makefile`
- `main.cpp`
- `Zombie.hpp`
- `Zombie.cpp`
- `zombieHorde.cpp`

### Build & run
```sh
cd ex01
make
./zombie
```

### Expected output (N = 5, name = "Foo")
```
Foo: BraiiiiiiinnnzzzZ...
Foo: BraiiiiiiinnnzzzZ...
Foo: BraiiiiiiinnnzzzZ...
Foo: BraiiiiiiinnnzzzZ...
Foo: BraiiiiiiinnnzzzZ...
Foo: destroyed
Foo: destroyed
Foo: destroyed
Foo: destroyed
Foo: destroyed
```

---

## ex02 — HI THIS IS BRAIN

### Objective
Create a `std::string` initialized to `"HI THIS IS BRAIN"`, a pointer `stringPTR` to it, and
a reference `stringREF` to it. Print the **memory address** and the **value** of each. Confirm
that a reference is an alias (same address) while the pointer holds its own address.

### Files required
- `Makefile`
- `main.cpp`

### Build & run
```sh
cd ex02
make
./brain
```

### Expected output
```
Memory address of the string variable: 0x...
Memory address held by stringPTR:      0x...
Memory address held by stringREF:      0x...
Value of the string variable:  HI THIS IS BRAIN
Value pointed to by stringPTR: HI THIS IS BRAIN
Value pointed to by stringREF: HI THIS IS BRAIN
```

---

## ex03 — Unnecessary violence

### Objective
Implement a `Weapon` class with a `type` (`getType()`, `setType()`). Implement `HumanA`
(holds a `Weapon` **by reference**, always armed) and `HumanB` (holds a `Weapon` **by
pointer**, may be unarmed). Both `attack()` methods print
`<name> attacks with their <weapon type>`.

### Files required
- `Makefile`
- `main.cpp`
- `Weapon.hpp` / `Weapon.cpp`
- `HumanA.hpp` / `HumanA.cpp`
- `HumanB.hpp` / `HumanB.cpp`

### Build & run
```sh
cd ex03
make
./violence
```

### Expected output
```
Bob attacks with their crude spiked club
Bob attacks with their crude spiked club
Jim attacks with their crude spiked club
Jim attacks with their some other type of club
```

---

## ex04 — Sed is for losers

### Objective
Write a program that takes three parameters: a `filename` and two strings `s1` and `s2`. It
opens `filename`, copies its content replacing every occurrence of `s1` with `s2`, and writes
the result to `<filename>.replace`. Handle errors gracefully.

### Files required
- `Makefile`
- `main.cpp`

### Build & run
```sh
cd ex04
make
./sed <filename> <s1> <s2>
```

### Expected output
No stdout output. The result is written to `<filename>.replace`.

---

## ex05 — Harl 2.0

### Objective
Implement a `Harl` class with four private methods `debug()`, `info()`, `warning()`,
`error()`. The public `complain(std::string level)` dispatches to the correct method using a
**pointer to member function** (no forest of if/else).

### Files required
- `Makefile`
- `main.cpp`
- `Harl.hpp` / `Harl.cpp`

### Build & run
```sh
cd ex05
make
./harl
```

### Expected output
```
[ DEBUG ]
I love having extra bacon for my 7XL-double-cheese-triple-pickle-special-ketchup burger.
[ INFO ]
I cannot believe adding extra bacon costs more money.
[ WARNING ]
I think I deserve to have some extra bacon for free.
[ ERROR ]
This is unacceptable! I want to speak to the manager now.
```

---

## ex06 — Harl filter

### Objective
Reuse `Harl` and add a **switch** on the level passed as an argument. It prints all messages
from that level onward. Unknown or "insignificant" levels are filtered out.

### Files required
- `Makefile`
- `main.cpp`
- `Harl.hpp` / `Harl.cpp`

### Build & run
```sh
cd ex06
make
./harlFilter <LEVEL>
./harlFilter WARNING
```

### Expected output (`./harlFilter WARNING`)
```
[ WARNING ]
I think I deserve to have some extra bacon for free.
[ ERROR ]
This is unacceptable! I want to speak to the manager now.
```
