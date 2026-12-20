# CSC103-Final Summary

## Updates History

### Chen Zhi Lin (Dec 20, 2026, 2:30 AM)

Added the `here` command in `gameEngine.cpp` and supporting output in `textUI`, fixed a comment typo in `main.cpp`, and refreshed `hashed`.

### Chen Zhi Lin (Dec 20, 2026, 2:17 AM)

Removed the unused savepoint/checkpoint files (`savepoint.*`, `saveIntegrity.*`, `savepoint.txt`, `savehashed`) from the repository, `CMakeLists.txt`, and `integrity.cpp`, and refreshed `hashed`.

### Chen Zhi Lin (Dec 20, 2026, 2:15 AM)

Added FNV-1a game integrity verification at startup (`integrity.cpp`/`h` and `hashed`), implemented the Black Cat riddle (with double-hashed answer and 1-in-5 early victory) and first-visit room dialogues, loaded 11 item ASCII art files via `data/items.txt` (`ENDASCII` + citations), added the `help` command and Room 19 `dill` victory ending, enabled the intro story (and fixed the `flashlight` typo), capped courage at `0`–`100` with nap resets on move, and added `nap` + `chocolate` to `Cedar Coat Closet`. Verified end-to-end across all 20 rooms.

### Mahian Tahmid (Dec 18, 2026, 4:11 PM)

Added the `rand()` mini-game (`case 2` — Hall of Shifting Doors) and `srand(time(0))` seeding in `gameEngine.cpp` for Room 18 (`hall-of-shifting-doors.txt`), and verified clean compilation with `g++`.


### Mahian Tahmid (Dec 18, 2026, 3:09 PM)

Completed Section 5 (Rooms 15–19): created `data/upstairs-landing.txt`, `data/toy-graveyard.txt`, `data/watchers-study.txt`, `data/hall-of-shifting-doors.txt`, and `data/boarded-attic.txt` using the updated map format. All 20 rooms are now complete.

### Chen Zhi Lin (Dec 18, 2026, 11:54 AM)

Added item pickup/use flags (`canPickup`, `canUse`) and toggleable state messages (`state0Text`/`state1Text`), wired `Player::useItem`, room `requiredItems` lock checks, movement courage drain with the 0-courage ending, and the `chocolate` command, fixed `textUI` header update order, and synced existing room files (0–14) to the new format.

### Mahian Tahmid (Dec 17, 2026, 9:16 PM)

Completed Section 4 (Rooms 10–14): created `data/front-foyer.txt`, `data/main-hallway.txt`, `data/cedar-coat-closet.txt`, `data/chimney-living-room.txt`, and `data/basement-furnace.txt`.
### Mahian Tahmid (Dec 17, 2026, 3:28 PM)

Completed Section 3 (Rooms 5–9): created `data/willies-front-yard.txt`, `data/whispering-lawn.txt`, `data/side-yard.txt`, `data/backyard.txt`, and `data/willies-porch.txt`.
### Mahian Tahmid (Dec 16, 2026, 9:27 PM)

Completed Section 2 (Rooms 0–4): updated `data/front-porch.txt` and `data/willies-block.txt`, and created `data/living-room.txt`, `data/bedroom.txt`, and `data/kitchen.txt`.

### Mahian Tahmid (Dec 16, 2026, 8:10 PM)
Wrote `data/beginning_story.txt`, mapped out all 20 rooms in `data/Maps.txt`, and renamed `willies-block.txt`.
### Chen Zhi Lin (Dec 16, 2026, 3:36 AM)

Added `item.cpp` to `CMakeLists.txt`, implemented `GameEngine` map loading (with `Location*` heap management, destructor cleanup, and visited-location tracking), wired up `data/beginning_story.txt` and `Location` getters, and built the status `header()` + `readText()`/`readHeader()` flow in `textUI`.

### Chen Zhi Lin (Dec 16, 2026, 1:16 AM)

Added getters and setters in `Player` for `suspicion`, `score`, and `courage`.

### Chen Zhi Lin (Dec 16, 2026, 1:13 AM)

Updated `Item` with `getName()` and `getDescription()`, and expanded `Player` to track `suspicion`, `score`, `courage`, and stacked inventory items (`addItem` with quantities).

### Chen Zhi Lin (Dec 16, 2026, 12:43 AM)

Added the `Item` class and `data/structure.txt` template, updated `front-porch.txt` to match the full room format, and implemented `Location` file parsing to load room details, required items, nap/minigame flags, dialogues, items, and exits from `data/maps.txt`.

### Chen Zhi Lin (Dec 11, 2026, 10:42 AM)

Structured the map data layout using `data/Maps.txt` as an index linked to individual room `.txt` files (starting with `front-porch.txt`), and updated `Location` and `Player` accordingly.

### Chen Zhi Lin (Dec 11, 2026, 9:50 AM)

Reviewed the final project requirements and confirmed `raylib` / a graphic UI isn't needed for the text-based adventure, so I removed `raylib`, `graphicUI`, and `drawtextbox` from the project and `CMakeLists.txt` to keep the codebase focused on the terminal experience.

### Chen Zhi Lin (Dec 11, 2026, 9:39 AM)

Added `.gitignore` and removed `build/` from Git tracking, wired all `.cpp` files into `CMakeLists.txt`, added header guards, started implementing `Player`, `GameEngine`, and `textUI` (along with fixing a `GameEngine` compile error), and verified that the project compiles and runs.

### Chen Zhi Lin (Dec 10, 2026, 11:20 PM)

Set up the C++17 and raylib build environment for both macOS and Windows, cleaned up old test files, and laid out the initial project structure with placeholder files for the core game logic, dual text/graphic UI, map data, and save/integrity handling.

