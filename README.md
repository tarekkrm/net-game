# Net

## Rules

The game *net* is a single-player logic puzzle.

The game consists of a 5x5 grid with squares containing pieces, comparable to cables or pipes, which can be rotated by a quarter turn in the clockwise (or anti-clockwise) direction. These pieces have a certain shape (endpoint, segment, corner, or tee) and a certain orientation (N, E, S, W). Each shape consists of one or more arms, connected to the center of the square, called *half-edges*.

By convention, here is the representation of the pieces based on their shape and orientation that we will use.

![](misc/pieces.png)

Here is the text representation of the pieces, to allow for display in a Linux terminal.

```
|          |  N  |  E  |  S  |  W  |
| -------- | --- | --- | --- | --- |
| endpoint |  ^  |  >  |  v  |  <  |
| segment  |  |  |  -  |  |  |  -  |
| corner   |  └  |  ┌  |  ┐  |  ┘  |
| tee      |  ┴  |  ├  |  ┬  |  ┤  |
```

**Original Rule**: According to the Simon Tatham's Portable Puzzle Collection, the game rule is simply stated as follows: *Rotate the pieces in the grid squares so that they come together in a single connected network, without loops.*

You can try the original game [here](https://www.chiark.greenend.org.uk/~sgtatham/puzzles/js/net.html).

Indeed, by rotating the pieces, it is possible to correctly match the half-edges of two adjacent squares, so that they connect the centers of the squares (or *vertices*), forming an *edge*. 

**Edge status**: Given a square *s* and the adjacent square *s'* in the direction *d*, these two squares are said to be *well-matched* if there are two half-edges connected head-to-tail in this direction (`status=MATCH`). If there is only one half-edge, the two squares are said to be *mismatched* (`status=MISMATCH`). Otherwise, there may be no half-edges at all, ie. *no edge* (`status=NOEDGE`). If the square is at the border of the grid, and there is no adjacent square in the direction *d*, everything happens as if the adjacent square were empty.

![](misc/edges.png)

When all the half-edges are correctly matched, the game is said to be *well-paired* and forms a *graph* (a set of vertices connected by edges).

To win the game, the rule specifies that all the edges must be connected together (in a single component), which is more formally called a *connected graph*. Furthermore, the original rules specify that the game must not contain any loops, meaning that the underlying graph must be *acyclic*.

**Update**: In the version of the game we are considering this year, we modify two points of the original rule.

* First, we allow the grid to have empty squares.
* Second, we accept solutions with loops.

By convention, the square in the *i*-th row and *j*-th column of the grid is
referred to as the coordinate `(i, j)`, and the coordinate `(0, 0)` corresponds to 
the top left corner (like in
[matrices](https://en.wikipedia.org/wiki/Matrix_(mathematics))). Given a square `(i,j)` 
and a direction `d`, we can define the *adajacent square* in this direction.

## Example

As an example, let's see the instance of the game, considered thereafter as the
*default* game:

```
     0 1 2 3 4 
     ----------
  0 |┘ ^ < └ v |
  1 |┬ ┤ ┴ ├ ├ |
  2 |> ^ ┤ < - |
  3 |v ┬ ┴ ┘ | |
  4 |> ┤ v > v |
     ----------
```

Hereafter, its solution:

```
     0 1 2 3 4 
     ----------
  0 |┌ < > ┐ v |
  1 |├ ┬ ┬ ┴ ┤ |
  2 |^ ^ ├ < | |
  3 |> ┬ ┴ ┐ | |
  4 |> ┴ < ^ ^ |
     ----------
```

This text representation will be the one used in our game, and more especially
in the `game_print()` function used by the `game_text` program.

## Project Architecture

Our project is based on a single library named *game* library (`libgame.a`),
whose interface is divided into several header files:

* Basic Game Functions: @ref game.h
* Auxiliary Game Functions: @ref game_aux.h
* Extended Game Functions: @ref game_ext.h

This interface manipulates an [opaque data
type](https://en.wikipedia.org/wiki/Opaque_data_type), that is the structure
@ref game, by means of pointers or const pointers (@ref cgame).

About Const Pointer:

* See also: <http://www.geeksforgeeks.org/const-qualifier-in-c/>
* See also this more technical discussion: <http://stackoverflow.com/questions/8504411/typedef-pointer-const-weirdness>

Based on this library, our project will provide several programs, including but
not limited to the following:

* `game_text`: a simple text-based program to play our game in a terminal ;
* `game_test`: a program with many tests to check the validity of the library
  functions ;
* `game_solve`: a program that computes the solution of a given game instance ;
* `game_sdl`: a program to play our game in graphic mode (based on the SDL
  library).

## Graphical Interface (SDL2)

We have also implemented a graphical interface using SDL2 through the program `game_sdl`. This interface offers:

- A dynamic display of the game grid, centered in the window.
- A resizable grid: the interface automatically adapts to the window size.
- Intuitive interaction using mouse and keyboard:
  - Left click: rotate a piece clockwise  
  - Right click: rotate a piece counterclockwise  
  - Arrow keys: move the selection within the grid  
  - SPACE / ENTER: play a move  
  - ESC: quit the game

- Interactive buttons at the bottom of the screen accessible with the mouse:
  - `RESTART`: restart the game
  - `UNDO` / `REDO`: undo/redo the last move
  - `SHUFFLE`: shuffle the orientations of the pieces
  - `SOLVE`: automatically solve the puzzle
  - `RANDOM`: generate a new random game
  - `SAVE`: a small circular button in the top-left corner, which displays a message when clicked: *"To save your game, press Ctrl + S"*

Messages also appear on screen to indicate:
- If the puzzle is solved (*Congratulations!*)
- If no solution exists for the current grid (*This game does not have a solution!*)

The resources used (images, fonts, game files) are stored in the `res/` directory and are automatically copied into the build folder using the following command in `CMakeLists.txt`:
```cmake
file(COPY res DESTINATION ${CMAKE_CURRENT_BINARY_DIR}))
```

## Error Policy

There are many different ways to deal with program errors... Concerning the
"game" library, we suppose that function calls to these interfaces (*game.h*,
...) must systematically be made with valid arguments (see preconditions). Also,
the behavior of the library is not defined if a third-party program passes bad
arguments to it. In practice, this means that the responsibility of checking
that the arguments are valid is relieved to the high-level program (*game_text*,
...). In short, [garbage in, garbage
out](https://en.wikipedia.org/wiki/Garbage_in,_garbage_out).

In order to debug your program easily, we recommend to use the `assert()` macro,
as it allows you to activate checks only in DEBUG mode and not in RELEASE mode.
More precisely, if you pass the `-DNDEBUG` option at compilation time, the macro
`assert()` generates no code, and hence does nothing at all.

For example:

```C
#include <assert.h>
#include <stdlib.h>

/** duplicate an array of integer and return it */
int* copyArray(int size, int * array)
{
  assert(size > 0);                           // check size parameter
  assert(array != NULL);                      // check array parameter
  int * newarray = malloc(size*sizeof(int));  // allocate memory for a new array
  assert(newarray != NULL);                   // check memory allocation
  for(int i = 0 ; i < size ; i++)             // copy array values
    newarray[i] = array[i];
  return newarray;
}
```

## Autors 
Chafi Chihab  
Rani Abdo  
Tarek Krayem

## References

* <https://en.wikipedia.org/wiki/net>
* <https://www.chiark.greenend.org.uk/~sgtatham/puzzles/js/net.html>
