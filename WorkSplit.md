# Joudy: Engine, Game Flow, Menus, Cutscene #
Window, OpenGL 3.3+ context, shaders, main loop, delta time
Shared drawing helpers (do these first, since everyone depends on them):
rect, circle, and polygon drawing with transforms
a color-tint uniform for the damage-red effect
a health bar function
text rendering
State machine: Main Menu → Cutscene → Playing ↔ Pause (Esc) → Win/Lose
All 3 menus: Start/Exit, Continue/Restart/Main Menu, and Restart/Main Menu
Restart logic, which calls a reset() that each module provides
10–20 s animated cutscene: reuses C’s player and D’s enemy models, includes dialogue subtitles, and shows what’s being defended and why
Bonus: sound (music, 4+ effects, settings menu with volume up/down/mute)


#  Baron: Playfield, Environment, UI & Placement #
Lane grid and a home base model that’s distinct from the environment
5+ environmental elements that fit your theme. For a cyberpunk Japan setting, that could be neon signs, lanterns, vending machines, power lines, a torii gate, or rain.
Lane hover highlight, plus click to toggle selection (multiple lanes allowed)
W/↑ and S/↓ trigger jump/duck on players in the selected lanes. B calls C’s jump() / duck().
Player cards UI:
grayscale and no hover response when locked
normal colors and hover response when unlocked
automatic lock/unlock as coins rise and fall
Coin counter shown at the top of the screen
Unlock costs: melee = X, ranged = 2X, defense = 3X. Starting coins must cover 3 melee players.
Placement flow: select a card and a lane, then spawn the player at the leftmost position by calling C’s spawn function


# Jana: Players #
3 distinct player models, differing in shape and equipment, not just color
Melee: walks right, with the weapon animating in hand. 5 HP, deals 1 damage.
Ranged: walks right and fires a projectile that animates on hit and disappears. 5 HP, 1 damage, and never hits other players.
Defense: stationary, 7 HP, no attack. It shields players behind it in the same lane, and jump/duck doesn’t affect it.
Jump/duck animations and the logic for dodging HIGH and LOW attacks
Stopping and fighting on collision with an enemy
Damage feedback (red tint that intensifies, or scaling down), an always-visible health bar, and removal on death
Picking up collectibles on collision, which calls addCoins


# Mohamed Alaa: Enemies, Waves, Win/Lose #
3 distinct enemy models whose look communicates their attack type
Easy: attacks from above (HIGH), normal speed, 5 HP, 1 damage
Medium: attacks from below (LOW), normal speed, 5 HP, 1 damage
Hard: runs at players, melee, 7 HP, 2 damage
Enemy projectiles and attacks, with hit checks that call C’s takeDamage
Wave spawner using random lanes and spawning at the right edge:
Wave 1: ≥3 enemies, easy only
Wave 2: ≥5 enemies, easy and medium
Wave 3: ≥10 enemies, all three types
Wave ends after its last spawn. The next wave starts only once the screen is clear.
Damage tint or scaling, health bar, and a collectible drop on death
Win/lose detection: any enemy reaching the home base means you lose and everything freezes; all 3 waves cleared means you win. D signals A’s state machine.