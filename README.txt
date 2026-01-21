# DC-MST (DCC059/UFJF) — Como compilar e executar
## Pré-requisitos

### Windows
Use **MSYS2 MinGW64** com:
- `g++` (GCC)
- `cmake`
- `make`

No terminal **MSYS2 MinGW64**, instale/atualize:
```bash
pacman -Syu
pacman -S mingw-w64-x86_64-gcc cmake make

***(Caso precise)***
mkdir build
cd build
cmake ..
cmake --build . -j

Dentro da pasta **Build** rode:
./dcmst ../Data/crd100 3 guloso
./dcmst ../Data/crd100 3 grasp
./dcmst ../Data/crd100 3 reativo