# Turn-Based Battle (C++20)

A small console turn-based battle game written in C++20. You fight a simplified AI-controlled
enemy: each turn you can attack or heal, spending SP to restore HP. Damage is random
(20-30), and the enemy only considers healing when its HP is low. The first to reach
0 HP loses.

## Build and run

```bash
g++ -std=c++20 main.cpp -o rpg
./rpg
```

In CLion, just open the folder and run the `main.cpp` target.

## Screenshot

![Gameplay screenshot](screenshot.png)

JOHN 1000 is the PLAYER

THE FRENCH OILER is the ENEMY
