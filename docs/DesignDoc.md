# Design Doc

## Milestones
1. Dungeon crawler (current)
2. City building and management
3. Open world and faction wars

## Milestone 1: Player combat
- Weapons are Data Assets, shared by player and NPCs.
- Each weapon has two animation sets: player (fancy) and NPC (simple).
- Bosses have their own Animation Blueprints and abilities.
- Two weapon slots. Press a slot key to activate it, press again to
  deactivate. Pressing the other key switches directly.
- Empty slot = unarmed combat.
- Spell slots filled by drag and drop from the spell library.
- Dash is a spell/ability (variants come in milestone 3).
- Combo system leading to a finisher (built last).

## Tech decisions
- Gameplay Ability System for spells, dash, combos.
- Linked Anim Layers for per-weapon animation.
- Data-driven items, enemies, and spells.
- Factions seeded early (faction tag on characters).


## Done (Milestone 1)
- Player character: GAS base, attributes, Enhanced Input
- Out-of-combat locomotion: idle, walk/run/sprint (8-way, start/loop/end),
  directional sprint starts, pivots, lean, jump, double jump, landing
- Gaits: run default, Left Ctrl walk toggle, hold Shift sprint
- Camera-independent movement when not strafing