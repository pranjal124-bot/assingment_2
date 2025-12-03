========================================
🎯 GAME LOGIC ANALYSIS (PART 1, OBJECTIVE 1)
========================================

The game is a simple endless runner/dodger built for a Windows console environment.
The player moves horizontally to avoid falling obstacles.

----------------------------------------
🎮 GAME STATE VARIABLES
----------------------------------------

1. x  (Player Lane Position)
   - Values: 0 = Left, 1 = Middle, 2 = Right
   - Initial Value: 1

2. step  (Obstacle Vertical Position)
   - Values: 0 (Top) to 10 (Bottom)
   - Initial Value: 0

3. obstaclePos  (Obstacle Lane Position)
   - Values: 0, 1, or 2
   - Initialized: rand() % 3

----------------------------------------
🔄 GAME LOOP  (while (1))
----------------------------------------

1. INPUT HANDLING
   - _kbhit() checks for keypress.
   - getch() reads the key.
   - Movement:
       • Left Arrow  (ASCII 75): Move left if x > 0
       • Right Arrow (ASCII 77): Move right if x < 2

2. DRAWING / RENDERING
   - clear_screen_fast() avoids flicker by resetting cursor to (0,0).
   - Top border printed: |--- --- ---|
   - Road drawn for 10 rows:
       • If row == step → draw obstacle in obstaclePos lane
       • Else → draw empty lane line
   - Bottom row → draws player character based on x

3. COLLISION DETECTION
   - Condition: step == 10 AND x == obstaclePos
   - If true:
       • Stop background music
       • Play impact.wav
       • Wait 2.5 sec
       • Print "GAME OVER!"
       • Exit loop

4. MOVEMENT / SPEED
   - Sleep(120 ms) controls game speed (obstacle falling speed)
   - step++ moves obstacle downward

5. OBSTACLE RESET
   - If step > 10:
       • step = 0
       • obstaclePos = rand() % 3

----------------------------------------
🎶 AUDIO IMPLEMENTATION
----------------------------------------

• Background Music:
  PlaySound("bg.wav", NULL, SND_ASYNC | SND_LOOP)

• Impact Sound:
  PlaySound("impact.wav", NULL, SND_ASYNC)

• Requirements:
  - Files: bg.wav, impact.wav
  - Library: <mmsystem.h> and winmm.lib

========================================
END OF GAME LOGIC ANALYSIS
========================================
