# HexDumper

Hex dumper for files that can read input from pipe and use custom dec or hex offsets

# Building from source

No additional dependences required.
To build project type `make` in the source directory.
Binaries can be found in `build` directory.

## Usage:

`dumper <name of file> <optional offset>`
or
`*some command* | dumper` for pipe. In this case passing offset is not supported


