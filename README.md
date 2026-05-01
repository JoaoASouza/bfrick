# bfrick

`bfrick` is a small Brainf*ck interpreter written in C.

## Features

- Executes Brainf*ck source files
- Uses a 30,000-cell tape
- Supports `>`, `<`, `+`, `-`, `.`, `,`, `[`, and `]`
- Handles nested loops

## Build

From the project root:

```sh
cc bfrick.c -o bfrick
```

## Usage

```sh
./bfrick examples/helloworld.bf
```

## Examples

The `examples/` directory contains sample Brainf*ck programs:

- `add.bf`
- `helloworld.bf`
- `keys.bf`
- `multiply.bf`
- `name.bf`

## License

This project is licensed under the MIT License. See `LICENSE` for details.
