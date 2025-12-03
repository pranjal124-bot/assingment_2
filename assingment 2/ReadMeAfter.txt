Console Dodger – Improved C Game (TXT Version)

Added Features
1. Score System — Player earns +10 points for every obstacle avoided.
2. Player Lives — Player has 3 lives instead of instant game over.
3. Difficulty Levels — Easy / Normal / Hard. Speed increases with score.

How to Play
- Move Left  : Left Arrow
- Move Right : Right Arrow
- Quit Game  : Q
- Choose Difficulty: 1 / 2 / 3

Objective
Dodge falling obstacles. Each avoided obstacle gives +10 points.

Lives
Start with 3 lives. Collision = lose 1 life. Game ends at 0 lives.

Difficulty Levels
1. Easy   – Slow speed
2. Normal – Default speed
3. Hard   – Fast speed

Dynamic Speed Up
Every 50 score, game becomes faster.

Requirements
- Windows OS
- MinGW GCC or MSVC
- conio.h and WinAPI support
- Optional WAV files (bg.wav, impact.wav, point.wav)

Compile (GCC)
gcc -o dodger.exe main.c -lwinmm

Run:
dodger.exe

Compile (MSVC)
- Create console project
- Add main.c
- winmm.lib auto linked

Files
- main.c
- bg.wav (optional)
- impact.wav (optional)
- point.wav (optional)

Future Improvements
- High score save
- Power-ups
- More obstacle types
