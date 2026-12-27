<p align="center">
  <img src="assets/UI/logo/logo.png" alt="Logo" width="500">
</p>


# AFTER IMAGE

It's a top-down survival Game where your past moments will become your own nemesis. You'll be collecting **Energy Orbs** to raise your score and every **10 Seconds**, a ghost would appear, each ghost would replay your previous moments(*AfterImage*). 

!! Touching a ghost would end ur run, lol 

[**` ↗ PLAY NOW `**](https://shatteredcupcake.itch.io/afterimage) 

## Overview

### How to play
- Collect Energy Orbs to increase your score
- The More the ghosts the more will be your score multiplier
- Touching an active ghost will end your run

### Screenshots
<table>
  <tr>
    <td><img src="pluh/s1.png" alt="Screen 1" width="300"></td>
    <td><img src="pluh/s5.png" alt="Screen 1" width="300"></td>
  </tr>
  <tr>
    <td><img src="pluh/s3.png" alt="Screen 1" width="300"></td>
    <td><img src="pluh/s4.png" alt="Screen 1" width="300"></td>
  </tr>
</table>

### Controls

| Controls | What it does|
| --- | --- | 
| WASD | Move |
| ESC | Pause | Resume |
| R | restart |

### Scoring System

| Active Ghosts | Normal Orb | Large Orb |
| --- | --- | --- | 
| 0 | 1 | 10 |
| 1 | 2 | 20 |
| 3 | 4 |  40 |
| 5 | 6 |  60 |


## Tech Stack

| Component | Technology |
| --- | --- |
| Langauge | C++ 17 | 
| Graphics | Raylib | 
| Editor | Visual Studio Code | 
| Desktop Compiler | GCC / MSYS2 UCRT64 | 
| Version Control | Git and Github | 
| Web Compiler | Emscripten | 
| Build System | CMake | 
| Time Tracking | Hackatime | 
| Distribution | Itch.io HTML5 | 

## Files

| Directory | Purpose |
| --- | --- |
| src/ | C++ Implementation files | 
| include/ | Header Files | 
| assets/textures/ | Sprites and backgrounds | 
| assets/audio | Music and sound effetcs | 
| docs/ | Documentation | 
| build/desktop/ | Generated Windows build files | 
| build/web/ | Genrated Browser Build files | 
| CMakeLists.txt | Build Config | 
| README.md | Project Introduciton | 
| .gitignore | Git exclusion rules  | 

## Build Locally

#### For desktop
```
cmake --preset desktop
cmake --build --preset desktop
.\build\desktop\AfterImage.exe
```

#### For Web
After Activating Emscripten
```
cmake --preset web
cmake --build --preset web
python -m http.server 8000 --directory build/web
```

## AI Assistance 

AI was used for planning, explain programming concept, reviewing code, debugging, and helping with documentation and details. I implemented the game systems and created the graphics / assets using Krita. 
