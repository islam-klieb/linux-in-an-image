# Needs: emscripten, python3
emcc -std=c++17 -O3 -fwasm-exceptions -sMODULARIZE -sEXPORT_NAME=createCpu -sENVIRONMENT=web \
  -sALLOW_MEMORY_GROWTH -sINITIAL_MEMORY=100MB \
  -sEXPORTED_FUNCTIONS=_malloc,_startMachine,_runMachine,_pressKey,_isScreenOn,_pictureCount,_getPicture \
  web.cpp ../cpu-linux/[2-9]*.cpp -o cpu.js
python3 pack.py linux page.html ../linux cover.png
