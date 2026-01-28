# Dodge Rocks (C++ + raylib)

Game super simple: gerakkan player kiri/kanan untuk menghindari batu jatuh.
Skor berdasarkan lama bertahan.

## Requirements
- g++ (C++ compiler)
- raylib (installed)

## Build (Linux)
```bash
g++ main.cpp -o game -I/usr/local/include -L/usr/local/lib \
  -lraylib -lm -ldl -lpthread -lGL -lX11
```

## Run
```bash
./game
```
