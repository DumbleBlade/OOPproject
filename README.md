END SEM VERSION OF THE PROJECT 

requires raylib-cpp.

Download all these files in a single folder.

navigate to that folder then, run these commands in the terminal in that folder:

**LINUX** :

  cmake -B build -DCMAKE_BUILD_TYPE=Release
  
  cmake --build build -j
  
  ./build/MechanicsEngine
  

**WINDOWS** :

  cmake -B build
  
  cmake --build build --config Release
  
  .\build\Release\MechanicsEngine.exe
  
