# C++ Module 01 - Exercise 01 Notes

## File structure

- `Zombie.hpp` — class declaration
- `Zombie.cpp` — class implementation
- `ZombieHorde.cpp` — `zombieHorde()` function
- `Makefile` — build

---

## Zombie.hpp explained

```cpp
#ifndef ZOMBIE_HPP
#define ZOMBIE_HPP

#include <string>

class Zombie
{
public:
	Zombie();
	Zombie(std::string name);
	~Zombie();

	void announce(void) const;
	void setName(std::string name);

private:
	std::string _name;
};

#endif
```

- `#ifndef` / `#define` / `#endif` — **include guards**. Prevent the header from being included twice (which would cause "redefinition" errors when multiple `.cpp` files include it).
- `#include <string>` — brings in `std::string`.
- `class Zombie` — declares the class.
- `public:` — accessible from outside.
  - `Zombie();` — default constructor (no args).
  - `Zombie(std::string name);` — parameterized constructor.
  - `~Zombie();` — destructor.
  - `void announce(void) const;` — prints the zombie message. `const` = doesn't modify the object.
  - `void setName(std::string name);` — sets the name after construction.
- `private:` — only the class itself can access.
  - `std::string _name;` — the zombie's name.

---

## Why are constructors public?

Constructors and the destructor are in the `public:` section:

```cpp
public:              // constructors & destructor live here
	Zombie();
	Zombie(std::string name);
	~Zombie();
private:
	std::string _name;
```

Constructors must be public because they're called by code *outside* the class when you write `Zombie z;` or `new Zombie[N]`. If they were private, nobody except the class itself could create a `Zombie`.

`_name` is private for **encapsulation** — outside code must go through `setName()` / `announce()` instead of touching the data directly.

Note: private constructors *are* a real C++ technique (e.g. singletons), just not what we want here.

---

## Why the underscore in `_name`?

The underscore prefix is a **naming convention**, not a rule. It has zero effect on how the code works.

Reasons:
1. **Distinguish members from locals/params.** In `setName(std::string name)`, the parameter is `name` and the member is `_name` — no ambiguity.
2. **Instant recognition.** You immediately know `_name` is a member of the class.

Alternatives: `m_name` (m = member), `name_`, or `this->name`. All equivalent.

---

## `this->name` vs `_name`

`this->name = name;` is **not wrong** — it's valid and correct. It's just an alternative.

The ambiguity problem:

```cpp
void setName(std::string name)   // param "name"
{
    name = name;                 // BAD: assigns param to itself, does nothing
}
```

When a parameter has the same name as a member, `name` refers to the parameter (it shadows the member). `name = name;` copies the parameter onto itself.

`this->name` disambiguates — `this` is a pointer to the current object, so `this->name` means "the member named `name`":

```cpp
void setName(std::string name)
{
    this->name = name;   // OK: member = parameter
}
```

So `this->name` and `_name` solve the same problem two different ways. The underscore just skips typing `this->` every time — purely ergonomic; both compile to the same thing.

---

## Why two constructors?

Two constructors = two different ways to create a `Zombie`, depending on what you know at creation time.

1. **`Zombie(std::string name)`** — you know the name right away:
   ```cpp
   Zombie z("Bob");   // name set immediately
   ```

2. **`Zombie()`** — you *don't* have the name yet, so you make an "empty" zombie and fill in the name later with `setName()`:
   ```cpp
   Zombie z;
   z.setName("Bob");
   ```

**Why we need both in this exercise:** `zombieHorde` allocates a whole array at once:

```cpp
Zombie* horde = new Zombie[N];
```

`new Zombie[N]` creates N zombies — but C++ only allows you to pass *one* name to that expression, and it would give all N zombies the same name. Also, the subject wants you to fill names in a loop. So the array uses the **default constructor** (no name), then the loop calls `setName()` on each one.

The parameterized constructor is still useful for creating a single named zombie directly.

In short: **default constructor** = array allocation; **parameterized constructor** = direct single creation.

## What is `this->name`?

`this` is a pointer to the current object, so `this->name` means "the member named `name`".

## Why `_name`?

- `this->name` and `_name` solve the same problem two different ways — both fine. The underscore just lets you skip typing `this->`.
- `_name` is just shorter to type than `this->name` every time. It's purely ergonomic — both compile to the same thing.

---

## Why are constructors defined differently than normal functions?

Compare a constructor with a normal method side by side:

```cpp
// constructor
Zombie(std::string name);

// normal function
void setName(std::string name);
```

Four differences jump out:

1. **No return type.** A normal function must declare what it returns (`void`, `int`,
   `std::string`, …). A constructor has *no* return type — not even `void`. It doesn't
   return a value; its job is to *initialize* the object, which the compiler does for you.

   ```cpp
   Zombie::Zombie(std::string name) : _name(name) {}   // no return type
   void  Zombie::setName(std::string name) { ... }     // void
   ```

2. **The name is fixed to the class name.** `Zombie`'s constructor *must* be called
   `Zombie`. You cannot name it `init()` or anything else — the compiler looks for a
   function with the same name as the class.

3. **It runs automatically.** You never call a constructor like `z.setName("Bob")`. It
   fires by itself the moment an object is created (`Zombie z;` or `new Zombie`). This is
   why it needs a special, un-callable form.

4. **It uses an initializer list instead of a body assignment.** The `: _name(name)` part
   after the signature is the **member initializer list**. It initializes `_name` *before*
   the constructor body runs.

   ```cpp
   Zombie::Zombie(std::string name) : _name(name) {}   // init-list
   Zombie::Zombie(std::string name) { _name = name; }  // body assignment (works too)
   ```

   Both work for `std::string`, but the initializer list is preferred: it constructs the
   member directly instead of default-constructing it first and then overwriting it.

The reason for all this: a constructor isn't a regular "do something" function. It's a
**lifecycle hook** the compiler calls to turn raw memory into a valid object. The language
gives it special rules (fixed name, no return type, auto-invocation, init-list) so the
compiler can always find and run it when an object comes into existence.

Other rules that follow from it being special:

- It can be **overloaded** (like `Zombie()` and `Zombie(std::string)`).
- It **cannot** be `static`, `virtual`, or `const`.
- It is **not inherited** by derived classes.