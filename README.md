END SEM VERSION OF THE PROJECT 

**requires CMake** 

requires raylib-cpp. (will install automatically if using CMake and cmds below)

Download all these files in a single folder.


**USING CMKAKE:**
  navigate to that folder then, run these commands in the terminal in that folder:
  
  **LINUX** :
  
  rm -rf build
  
  cmake -B build -DCMAKE_BUILD_TYPE=Release
  
  cmake --build build -j
  
  ./build/MechanicsEngine
  
  **WINDOWS** :
  
  cmake -B build
  
  cmake --build build --config Release
  
  .\build\Release\MechanicsEngine.exe

**if not using CMAKE:**

**LINUX** : 

If raylib installed statically(direct download from repo): g++ -std=c++17 -O2 main.cpp PhyEng.cpp shapes.cpp vec.cpp -I~/raylib/src -L~/raylib/src -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o sim && ./sim 

If raylib installed via apt or sudo make install globally : g++ -std=c++17 -O2 main.cpp PhyEng.cpp shapes.cpp vec.cpp -lraylib -lGL -lm -lpthread -ldl -lrt -lX11 -o sim && ./sim
