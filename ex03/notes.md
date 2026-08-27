# C++ Module 01 - Exercise 03 Notes (Unnecessary violence)

## Objective

Create a `Weapon` class, then two humans (`HumanA` and `HumanB`) that each own a `Weapon`
and can attack with it. The whole exercise is about **references vs pointers** when one
object holds another.

- `HumanA` holds its `Weapon` by **reference** (passed in the constructor).
- `HumanB` holds its `Weapon` by **pointer** (set later via `setWeapon()`).

Output for every attack:

```
<name> attacks with their <weapon type>
```

---

## The `Weapon` class

```cpp
class Weapon
{
public:
	Weapon(std::string type);
	const std::string& getType() const;
	void setType(std::string type);

private:
	std::string _type;
};
```

- `_type` — private attribute (encapsulation).
- `getType()` — returns a **const reference** to the type.
- `setType()` — replaces the type with a new one.

### Why does `getType()` return `const std::string&`?

A **reference** return avoids copying the string every time you call `getType()`. If it
returned `std::string` by value, each call would build a brand-new string.

- `const` — the caller may **read** it but not modify the weapon's type.
- `&` — the caller gets the *actual* string, not a copy.
- The trailing `const` — `getType()` doesn't modify the object, so it can be called on a
  `const Weapon`.

So `const std::string& getType() const;` reads: "returns a read-only reference to the type,
and does not change the object."

---

## `HumanA` — holds the weapon by reference

```cpp
class HumanA
{
public:
	HumanA(std::string name, Weapon& weapon);
	void attack() const;

private:
	std::string _name;
	Weapon& _weapon;   // reference
};
```

- `Weapon& _weapon` — a **reference member**. It must be initialized in the constructor
  (references can't be left unbound).
- `HumanA("Bob", club)` — the weapon is given at construction time.
- Because it's a reference, `_weapon` is *always* a valid weapon. `HumanA` is always armed.

`attack()`:

```cpp
std::cout << _name << " attacks with their " << _weapon.getType() << std::endl;
```

---

## `HumanB` — holds the weapon by pointer

```cpp
class HumanB
{
public:
	HumanB(std::string name);
	void setWeapon(Weapon& weapon);
	void attack() const;

private:
	std::string _name;
	Weapon* _weapon;   // pointer
};
```

- `Weapon* _weapon` — a **pointer member**. It can start unset (null) and be attached later.
- `HumanB("Jim")` — no weapon yet. `_weapon` starts as `nullptr` (or unset).
- `setWeapon(Weapon& weapon)` — takes the weapon and stores its address:

  ```cpp
  void HumanB::setWeapon(Weapon& weapon) { _weapon = &weapon; }
  ```

`attack()`:

```cpp
std::cout << _name << " attacks with their " << _weapon->getType() << std::endl;
```

Note `->` instead of `.` because `_weapon` is a pointer.

---

## HumanA vs HumanB — why the difference?

| | HumanA | HumanB |
|---|---|---|
| Member | `Weapon& _weapon` (reference) | `Weapon* _weapon` (pointer) |
| Weapon given | In the **constructor** | Later via `setWeapon()` |
| Always armed? | Yes (reference can't be empty) | No (pointer can be null) |
| Access | `_weapon.getType()` | `_weapon->getType()` |

The exercise makes you use both so you feel the practical difference:

- A **reference** must be bound the moment it's created → perfect when you *know* the weapon
  at construction (`HumanA`).
- A **pointer** can be null and rebound later → perfect when the weapon might not exist yet
  (`HumanB`).

---

## The subject's `main`

```cpp
int main()
{
	{
		Weapon club = Weapon("crude spiked club");
		HumanA bob("Bob", club);
		bob.attack();
		club.setType("some other type of club");
		bob.attack();
	}
	{
		Weapon club = Weapon("crude spiked club");
		HumanB jim("Jim");
		jim.setWeapon(club);
		jim.attack();
		club.setType("some other type of club");
		jim.attack();
	}
	return 0;
}
```

Key observation: when `club.setType(...)` changes the weapon, **both** `bob` and `jim` see
the change. That's because they both refer to the *same* `club` object — a reference and a
pointer both just "point" to the original weapon; they don't copy it.

Expected output:

```
Bob attacks with their crude spiked club
Bob attacks with their some other type of club
Jim attacks with their crude spiked club
Jim attacks with their some other type of club
```

---

## Files required

- `Makefile`
- `main.cpp`
- `Weapon.hpp` / `Weapon.cpp`
- `HumanA.hpp` / `HumanA.cpp`
- `HumanB.hpp` / `HumanB.cpp`

---

## Key takeaways

- `getType()` returns `const std::string&` to avoid copies and prevent modification.
- A **reference member** must be initialized in the constructor (always armed).
- A **pointer member** can be null and set later (may be unarmed).
- Both a reference and a pointer let you observe changes to the same underlying object —
  no copying happens.
