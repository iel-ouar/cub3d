# cub3D · Raycasting engine

A team project that renders a first-person view of a 2D map in C. My work focused on parsing the scene file and checking its map, colors and texture settings.

## Build and run

Use Linux with X11, a C compiler, Make, MiniLibX and the X11, Xext and zlib development libraries. The Makefile expects the Linux MiniLibX sources in `minilibx-linux/` at the repository root. Obtain and build that dependency separately.

```sh
make -C minilibx-linux
make
./cub3D map.cub
```

Run from the repository root because the example scene uses relative texture paths. Move with W, A, S and D. Turn with the left and right arrows. Press Escape to quit.

## From file to frame

1. [map.cub](map.cub) defines four wall textures, floor and ceiling colors, and a grid with a player start.
2. [The parser](parsing/) validates the scene and initializes the game state.
3. [Raycasting](cast_rays.c) finds wall intersections for the current view. [The drawing loop](draw_loop.c) renders the frame.
4. [Input handlers](event_handlers.c) track pressed and released keys for movement.

Part of the 42 Network curriculum at 1337 Coding School.
