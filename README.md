# PlayStation 1 graphics programming examples
Some examples of using PlayStation 1 SDK (PsyQ) for graphics programming.

## Requirements and installation
* Install everything according to this [guide](https://github.com/ABelliqueux/nolibgs_hello_worlds) using Nolibgs Hello Worlds repository.
* PS1 emulator (like PCSX-REDUX, get it [here](https://github.com/pcsx-redux/pcsx-redux) or DuckStation, get it [here](duckstation.org))

## How to compile and run
Run the make command (which compiles everything needed according the Makefile contents) in your console while in the example directory like this:
```
make
```
Drag and drop the compiled PS1 executable (ps-exe extension) to PCSX-REDUX and run it going to menu "Emulation" -> "Start emulation"

To clean the compilation results execute this command while in the example directory:
```
make clean
```

Have fun!

# References
* Lameguy's PlayStation Programming Series: https://www.breck-mckye.com/psnoobsdk-docs/
* PSX Arthus: https://psx.arthus.net/starting.html
* PlayStation Architecture: https://www.copetti.org/writings/consoles/playstation/
