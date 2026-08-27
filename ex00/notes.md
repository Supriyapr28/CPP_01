# C++ Module 01 - Exercise 00 Notes (BraiiiiiiinnnzzzZ)

## Objective

Implement a `Zombie` class with a private `name` and an `announce()` method, then create
zombies two different ways:

- `newZombie(name)` — allocates a zombie **on the heap** (`new`), returns a pointer to it.
- `randomChump(name)` — creates a zombie **on the stack**, which announces itself immediately.

The goal is to understand **heap vs stack** allocation and who is responsible for deleting
the zombie.

### Files required
- `Makefile`
- `main.cpp`
- `Zombie.hpp` / `Zombie.cpp`
- `newZombie.cpp`
- `randomChump.cpp`

---

## The `Zombie` class

```cpp
class Zombie
{
private:
	std::string name;

public:
	Zombie(std::string n);
	~Zombie();
	void announce(void);
};
```

- `name` is private → encapsulation; only `Zombie` touches it.
- `Zombie(std::string n)` — constructor stores the name.
- `~Zombie()` — destructor, prints that the zombie is destroyed.
- `announce()` — prints `<name>: BraiiiiiiinnnzzzZ...`.

```cpp
void Zombie::announce(void)
{
	std::cout << name << ": BraiiiiiiinnnzzzZ..." << std::endl;
}
```

---

## Heap vs stack

### `newZombie` — heap

```cpp
Zombie* newZombie(std::string name)
{
	return new Zombie(name);   // allocated with new → lives until delete
}
```

`new` allocates on the **heap**. The zombie survives after `newZombie` returns, because only
the pointer is returned, not the object. **You** are responsible for deleting it:

```cpp
Zombie* ptr = newZombie("Bob");
ptr->announce();
delete ptr;              // must delete, or it leaks
```

### `randomChump` — stack

```cpp
void randomChump(std::string name)
{
	Zombie zombie(name);   // local variable → on the stack
	zombie.announce();
}                          // zombie destroyed here automatically
```

The zombie lives on the **stack** and is destroyed automatically when `randomChump` ends —
no `delete` needed. The destructor runs as the function exits.

---

## `delete` vs destructor

- The **destructor** runs for both: heap zombies when you `delete`, stack zombies when the
  scope ends.
- The difference is *who triggers it*: you (`delete`) vs the compiler (scope exit).

---

## The `main` flow

```cpp
Zombie* ptr = newZombie("Bob");   // heap: created, you own it
ptr->announce();
delete ptr;                       // you free it

randomChump("Alice");             // stack: created and freed automatically
```

Expected output:

```
Bob: BraiiiiiiinnnzzzZ...
Bob is destroyed
Alice: BraiiiiiiinnnzzzZ...
Alice is destroyed
```

---

## Key takeaways

- `new` → heap, must be freed with `delete`.
- A local object → stack, freed automatically when scope ends.
- The destructor runs in both cases; the question is *when*.
- `newZombie` returns a pointer you must manage; `randomChump` handles its own lifetime.
